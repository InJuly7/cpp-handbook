/* demo-meta
{
  "id": "advanced.library.emplace_owned_resource",
  "learned": true,
  "title": "容器分配前先建立资源所有权",
  "standard": "c++11",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "emplace_owned_resource"
  ],
  "knowledge_points": [
    "插入前先用共享指针接管资源",
    "分配器的相等比较",
    "区分 std::move, 节点分配和元素移动构造",
    "分配失败时原拥有者仍持有资源",
    "区分清空链表时的对象销毁和节点存储释放"
  ],
  "prerequisites": [
    "advanced.library.shared_custom_deleters",
    "basic.19_library_topics.allocator",
    "advanced.type_system.type_aliases",
    "advanced.object_model.move_semantics"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/container/list/emplace_back.html",
    "https://en.cppreference.com/w/cpp/container/list/clear.html",
    "https://en.cppreference.com/w/cpp/utility/move.html",
    "https://en.cppreference.com/w/cpp/memory/shared_ptr/~shared_ptr.html",
    "https://en.cppreference.com/w/cpp/named_req/Allocator.html"
  ]
}
*/

#include <cassert>
#include <cstddef>
#include <list>
#include <memory>
#include <new>
#include <utility>

// 用枚举值作下标. 所有 FailAllocator<T> 共用这组计数, 也能记录节点分配器的调用.
enum Event { Allocate, AllocateFailed, Deallocate, Cleanup, DestroyItem, EventCount };
static int calls[EventCount] = {};

template <class T>
struct FailAllocator {
    using value_type = T;
    bool* fail;
    explicit FailAllocator(bool& flag) noexcept : fail(&flag) {}
    // 链表为节点创建分配器时复制这个指针, 各分配器都读取 main 里的同一个 fail.
    template <class U>
    FailAllocator(const FailAllocator<U>& other) noexcept : fail(other.fail) {}
    // 链表为新节点申请存储时, 通过 allocator_traits 调用 allocate.
    // 此时 T 是链表的内部节点类型. 这里不构造 Item.
    T* allocate(std::size_t count) {
        ++calls[Allocate];
        if (*fail) {
            ++calls[AllocateFailed];
            throw std::bad_alloc();
        }
        return std::allocator<T>{}.allocate(count);
    }
    // 归还链表节点的存储. Item 的存储由 cleanup 中的 delete 释放.
    void deallocate(T* memory, std::size_t count) noexcept {
        ++calls[Deallocate];
        std::allocator<T>{}.deallocate(memory, count);
    }
    // 相等的分配器可以互相释放对方分配的存储. 这里以是否共用同一个开关判断相等.
    template <class U>
    bool operator==(const FailAllocator<U>& other) const noexcept {
        // fail 和 other.fail 都是 bool* 指针. 比较它们是否指向同一个 bool 变量.
        return fail == other.fail;
    }
    template <class U>
    bool operator!=(const FailAllocator<U>& other) const noexcept {
        // *this 是左侧分配器对象. *this == other 调用上面的 operator==, 再将结果取反.
        return !(*this == other);
    }
};
struct Item {
    int& alive;
    explicit Item(int& count) : alive(count) { ++alive; }
    ~Item() {
        ++calls[DestroyItem];
        --alive;
    }
};

int main() {
    int alive = 0;
    bool fail = false;
    using Pointer = std::shared_ptr<Item>;
    {
        // 定义元素类型为 Pointer 的空链表 owners. 花括号里传入的是分配器, 没有插入元素.
        // 临时分配器 FailAllocator<Pointer>(fail) 在本条语句结束时析构, 链表保留自己的分配器.
        std::list<Pointer, FailAllocator<Pointer>> owners{FailAllocator<Pointer>(fail)};
        assert(owners.empty() && alive == 0);
        // get_allocator() 返回分配器的副本, 它的 fail 成员仍指向局部变量 fail.
        const auto allocator = owners.get_allocator();
        assert(allocator.fail == &fail && !*allocator.fail);
        bool other_fail = false;
        // 用 == 比较两个 FailAllocator<Pointer> 对象. operator== 比较它们的 fail 成员, 两者都保存 &fail.
        assert(allocator == FailAllocator<Pointer>(fail));
        // 用 != 比较两个分配器对象时调用 operator!=, 内部的 operator== 比较 &fail 和 &other_fail.
        // 两个 bool 的值虽然都是 false, 但地址不同, 所以 operator== 返回 false, operator!= 返回 true.
        assert(allocator != FailAllocator<Pointer>(other_fail));

        auto cleanup = [](Item* item) noexcept {
            ++calls[Cleanup];
            // delete 先调用 ~Item(), 再释放 Item 的存储.
            delete item;
            assert(calls[DestroyItem] == 1);
        };
        // new Item(alive) 构造 Item. owner 接管它, 控制块保存删除器 cleanup.
        Pointer owner(new Item(alive), cleanup);
        assert(owner && alive == 1 && owners.empty());

        // 用 std::move(owner) 初始化右值引用 alias. 它仍引用 owner, 没有移动构造或分配节点.
        const int before = calls[Allocate];
        Pointer&& alias = std::move(owner);
        assert(alias && owner.use_count() == 1 && calls[Allocate] == before);

        fail = true;
        assert(*allocator.fail);
        bool caught = false;
        // 1. std::move(owner) 只产生将亡值表达式, 不调用 allocate.
        // 2. emplace_back 通过 allocator_traits 调用节点分配器的 FailAllocator<T>::allocate.
        // 3. 此时 *fail 为 true, allocate 抛出 std::bad_alloc. owner 仍持有 Item.
        try {
            owners.emplace_back(std::move(owner));
        } catch (const std::bad_alloc&) {
            caught = true;
        }
        assert(caught && calls[AllocateFailed] >= 1);
        assert(owners.empty() && owner && alive == 1 && calls[Cleanup] == 0);

        fail = false;
        assert(!*allocator.fail);
        const int before_success = calls[Allocate];
        // 这次 emplace_back 再次调用 FailAllocator<T>::allocate, 由 std::allocator<T> 分配节点存储.
        // 分配成功后, 链表才转发实参, 在节点里移动构造 shared_ptr, 从 owner 接管原来的 Item.
        owners.emplace_back(std::move(owner));
        // 成功插入需要取得节点存储, 不依赖具体实现的分配次数.
        assert(calls[Allocate] > before_success);
        assert(!owner && owners.size() == 1 && owners.front().use_count() == 1 && alive == 1);

        // owners.clear() 销毁元素, 并释放所清除节点的存储.
        // 1. 链表销毁节点里的 shared_ptr, 调用 ~shared_ptr().
        // 2. 它是最后一个拥有者, 强引用计数从 1 降到 0, 调用控制块保存的 cleanup(item).
        // 3. cleanup 执行 delete item, 先调用 ~Item(), 再释放 Item 的存储.
        // 4. shared_ptr 析构完成后, 链表通过 allocator_traits 调用 FailAllocator<T>::deallocate, 由 std::allocator<T> 归还链表节点的存储.
        owners.clear();
        assert(owners.empty() && calls[Cleanup] == 1);
        assert(calls[DestroyItem] == 1 && alive == 0);
    }
    // 此时链表也已析构. 每次成功分配的存储都已归还, 失败的那次无须释放.
    assert(calls[Deallocate] == calls[Allocate] - calls[AllocateFailed]);
}

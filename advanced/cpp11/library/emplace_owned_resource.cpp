/* demo-meta
{
  "id": "advanced.library.emplace_owned_resource",
  "learned": false,
  "title": "容器分配前先建立资源所有权",
  "standard": "c++11",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "emplace_owned_resource"
  ],
  "knowledge_points": [
    "先用共享指针接管资源",
    "容器节点分配失败时拥有者仍可清理",
    "成功置入时移动拥有者",
    "确定的分配失败验证异常路径"
  ],
  "prerequisites": [
    "advanced.library.shared_custom_deleters",
    "basic.19_library_topics.allocator",
    "advanced.type_system.type_aliases"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/container/list/emplace_back.html",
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

template <class T>
struct FailAllocator {
    using value_type = T;
    bool* fail;
    explicit FailAllocator(bool& flag) noexcept : fail(&flag) {}
    template <class U>
    FailAllocator(const FailAllocator<U>& other) noexcept : fail(other.fail) {}
    T* allocate(std::size_t count) {
        if (*fail) {
            throw std::bad_alloc();
        }
        return std::allocator<T>{}.allocate(count);
    }
    void deallocate(T* memory, std::size_t count) noexcept { std::allocator<T>{}.deallocate(memory, count); }
    template <class U>
    bool operator==(const FailAllocator<U>& other) const noexcept {
        return fail == other.fail;
    }
    template <class U>
    bool operator!=(const FailAllocator<U>& other) const noexcept {
        return !(*this == other);
    }
};
struct Item {
    int& alive;
    explicit Item(int& count) : alive(count) { ++alive; }
    ~Item() { --alive; }
};
int main() {
    int alive = 0, deleted = 0;
    bool fail = false;
    using Pointer = std::shared_ptr<Item>;
    std::list<Pointer, FailAllocator<Pointer>> owners{FailAllocator<Pointer>(fail)};
    auto cleanup = [&deleted](Item* item) noexcept {
        ++deleted;
        delete item;
    };
    // 先建立资源拥有者, 再尝试可能分配失败的容器插入.
    // 用 new Item(alive) 创建资源, 以 cleanup 为删除器构造共享指针 owner.
    Pointer owner(new Item(alive), cleanup);
    fail = true;
    bool caught = false;
    // 节点分配被主动设为失败, 此时尚未移动 owner, 资源继续由它管理.
    try {
        owners.emplace_back(std::move(owner));
    } catch (const std::bad_alloc&) {
        caught = true;
    }
    assert(caught && owners.empty() && owner && alive == 1 && deleted == 0);
    fail = false;
    owners.emplace_back(std::move(owner));
    assert(!owner && owners.size() == 1 && alive == 1);
    owners.clear();
    assert(alive == 0 && deleted == 1);
}

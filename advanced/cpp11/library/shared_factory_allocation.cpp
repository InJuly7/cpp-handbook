/* demo-meta
{
  "id": "advanced.library.shared_factory_allocation",
  "learned": true,
  "title": "共享工厂与类专属分配函数",
  "standard": "c++11",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "shared_factory_allocation"
  ],
  "knowledge_points": [
    "直接 new 调用类专属分配函数",
    "make_shared 使用自己的存储分配路径",
    "弱引用存活时对象仍可先析构",
    "对象析构与存储回收分别观察"
  ],
  "prerequisites": [
    "advanced.library.shared_ptr",
    "advanced.library.weak_lock",
    "advanced.object_model.noexcept"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/memory/shared_ptr/make_shared.html"
  ]
}
*/

#include <cassert>
#include <cstddef>
#include <memory>
#include <new>

struct Item {
    // 前两个计数只记录本类的 operator new 和 operator delete 被调用的次数. alive 记录存活对象数.
    static int allocations, deallocations, alive;
    Item() { ++alive; }
    ~Item() { --alive; }
    // Item 内存分配函数
    static void* operator new(std::size_t count) {
        assert(count == sizeof(Item));
        // 使用全局作用域限定符 :: 调用全局分配函数, 避免递归调用自身.
        void* memory = ::operator new(count);
        ++allocations;
        return memory;
    }
    static void operator delete(void* memory) noexcept {
        ++deallocations;
        ::operator delete(memory);
    }
};
int Item::allocations = 0;
int Item::deallocations = 0;
int Item::alive = 0;
int main() {
    {
        // 执行 new Item 时, 优先在 Item 类作用域内查找 operator new.
        // 如果没有找到, 再到全局作用域查找.
        // 编译器自动提供第一个实参 sizeof(Item), 类型为 std::size_t.
        // 调用 Item::operator new(sizeof(Item)) 分配内存, allocations 加 1.
        // 随后调用 Item 的默认构造函数, alive 加 1.
        std::shared_ptr<Item> direct(new Item);
    }
    // direct 析构时先销毁 Item, alive 回到 0.
    // 随后调用 Item::operator delete, deallocations 加 1.
    assert(Item::allocations == 1 && Item::deallocations == 1 && Item::alive == 0);

    // make_shared 自行分配存储并构造 Item. 它不调用 Item::operator new, 所以只有 alive 增加.
    auto owner = std::make_shared<Item>();
    std::weak_ptr<Item> weak = owner;
    assert(Item::allocations == 1 && Item::alive == 1);
    // owner 是唯一的共享拥有者. 重置它时 Item 就析构了, weak 仍可用来查询是否过期.
    owner.reset();
    assert(Item::alive == 0 && weak.expired());
    // weak 放弃对控制块的最后一个弱引用. 上面的计数无法判断 make_shared 实际分配了几次存储.
    weak.reset();
}

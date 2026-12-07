/* demo-meta
{
  "id": "advanced.library.shared_factory_allocation",
  "learned": false,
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
    static int allocations, deallocations, alive;
    Item() { ++alive; }
    ~Item() { --alive; }
    static void* operator new(std::size_t count) {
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
        std::shared_ptr<Item> direct(new Item);
    }
    assert(Item::allocations == 1 && Item::deallocations == 1 && Item::alive == 0);
    // make_shared 使用自身分配路径, 因而此处类专属 operator new 的计数保持原值.
    // 用 std::make_shared<Item>() 创建 Item, 用返回的共享指针初始化 owner.
    auto owner = std::make_shared<Item>();
    std::weak_ptr<Item> weak = owner;
    assert(Item::allocations == 1 && Item::alive == 1);
    // 弱引用保留时, 最后一个强拥有者释放仍会先析构 Item 对象.
    owner.reset();
    assert(Item::alive == 0 && weak.expired());
    weak.reset();
    // 合并分配的次数和控制块布局由实现决定.
}

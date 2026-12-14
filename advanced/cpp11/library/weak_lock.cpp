/* demo-meta
{
  "id": "advanced.library.weak_lock",
  "learned": true,
  "title": "弱引用锁定与过期处理",
  "standard": "c++11",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "weak_lock"
  ],
  "knowledge_points": [
    "weak_ptr 不增加共享拥有者数量",
    "lock 一次操作获取有效的强引用",
    "最后一个强引用释放后对象销毁",
    "从过期弱引用构造 shared_ptr 抛出异常"
  ],
  "prerequisites": [
    "advanced.library.shared_ptr",
    "advanced.type_system.auto_deduction"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/memory/weak_ptr.html"
  ]
}
*/

#include <cassert>
#include <memory>

struct Item {
    int& alive;
    explicit Item(int& count) : alive(count) { ++alive; }
    ~Item() { --alive; }
};
int main() {
    int alive = 0;
    auto owner = std::make_shared<Item>(alive);
    // 用 owner 初始化弱指针 weak. weak 只观察 Item, 拥有者仍只有 owner 一个.
    std::weak_ptr<Item> weak = owner;
    // weak.expired() 检查被管理对象是否已被删除
    // weak.use_count() 查询共享所有者的数量.
    assert(owner.use_count() == 1 && weak.use_count() == 1 && !weak.expired());
    // weak.lock() 创建共享被管理对象的所有权的新 std::shared_ptr 对象.
    // 如果 weak 为空或已经过期, 返回的 shared_ptr 也为空.
    auto retained = weak.lock();
    assert(owner.use_count() == 2 && retained.use_count() == 2);
    // 重置 owner 后还剩 retained. alive 统计存活的 Item 个数, 所以仍为 1, 未调用析构函数.
    owner.reset();
    assert(retained.use_count() == 1 && alive == 1);
    // 重置最后一个拥有者 retained 后, Item 析构, weak 过期.
    retained.reset();
    assert(alive == 0 && weak.expired() && weak.use_count() == 0);
    // weak 已过期, lock() 返回空的 shared_ptr.
    // 直接用 weak 构造 shared_ptr 则抛出 std::bad_weak_ptr.
    auto absent = weak.lock();
    assert(absent == nullptr);
    bool caught = false;
    try {
        std::shared_ptr<Item> required(weak);
    } catch (const std::bad_weak_ptr&) {
        caught = true;
    }
    assert(caught);
    weak.reset();
}

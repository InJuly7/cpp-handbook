/* demo-meta
{
  "id": "advanced.library.weak_lock",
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
    "advanced.library.shared_ptr"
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
    std::weak_ptr<Item> weak = owner;
    assert(owner.use_count() == 1 && !weak.expired());
    auto retained = weak.lock();
    owner.reset();
    assert(retained && alive == 1);
    retained.reset();
    assert(alive == 0 && weak.expired());
    auto absent = weak.lock();
    assert(!absent);
    bool caught = false;
    try { std::shared_ptr<Item> required(weak); }
    catch (const std::bad_weak_ptr&) { caught = true; }
    assert(caught);
    weak.reset();
}

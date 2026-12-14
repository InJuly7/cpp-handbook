/* demo-meta
{
  "id": "advanced.library.weak_observers",
  "learned": true,
  "title": "观察者列表使用非拥有引用",
  "standard": "c++11",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "weak_observers"
  ],
  "knowledge_points": [
    "发布者保存观察者的 weak_ptr",
    "通知期间锁定并短暂持有观察者",
    "清除过期的观察者条目"
  ],
  "prerequisites": [
    "advanced.library.weak_lock",
    "basic.14_containers.vector"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/memory/weak_ptr.html"
  ]
}
*/

#include <cassert>
#include <cstddef>
#include <memory>
#include <vector>

struct Observer {
    int total = 0;
    void receive(int value) { total += value; }
};
class Subject {
    // subscribe 接收 shared_ptr 的 const 引用, 存入 observers_ 的是 weak_ptr, 不增加拥有者数量.
    std::vector<std::weak_ptr<Observer>> observers_;

   public:
    void subscribe(const std::shared_ptr<Observer>& observer) { observers_.push_back(observer); }
    void publish(int value) {
        auto position = observers_.begin();
        while (position != observers_.end()) {
            // lock() 成功时, 局部的 shared_ptr 对象 observer 让订阅者存活到本轮循环结束.
            auto observer = position->lock();
            if (observer) {
                observer->receive(value);
                ++position;
            } else {
                // 条目已过期.
                // Observer 对象已销毁, 从容器中移除对应的过期弱指针.
                // erase 返回指向下一个元素的迭代器, 若没有下一个元素则返回 end().
                position = observers_.erase(position);
            }
        }
    }
    std::size_t size() const { return observers_.size(); }
};
int main() {
    Subject subject;
    auto first = std::make_shared<Observer>();
    auto second = std::make_shared<Observer>();
    subject.subscribe(first);
    subject.subscribe(second);
    assert(first.use_count() == 1 && second.use_count() == 1);
    // 第一次通知两个订阅者, 各自的 total 都从 0 增到 3.
    subject.publish(3);
    assert(first->total == 3 && second->total == 3);
    first.reset();
    assert(subject.size() == 2);
    // 第二次通知时先移除 first 留下的过期条目, 再给 second->total 加 4.
    subject.publish(4);
    assert(subject.size() == 1 && second->total == 7);
}

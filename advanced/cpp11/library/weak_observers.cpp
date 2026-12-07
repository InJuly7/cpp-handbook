/* demo-meta
{
  "id": "advanced.library.weak_observers",
  "learned": false,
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
    // 声明弱指针容器 observers_, 每个元素观察一个 Observer.
    std::vector<std::weak_ptr<Observer>> observers_;

   public:
    void subscribe(const std::shared_ptr<Observer>& observer) { observers_.push_back(observer); }
    void publish(int value) {
        auto position = observers_.begin();
        while (position != observers_.end()) {
            // 每次通知只在调用期间持有强引用, 过期条目在此轮从订阅表移除.
            auto observer = position->lock();
            if (observer) {
                observer->receive(value);
                ++position;
            } else {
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
    subject.publish(3);
    assert(first->total == 3 && second->total == 3);
    first.reset();
    subject.publish(4);
    assert(subject.size() == 1 && second->total == 7);
}

/* demo-meta
{
  "id": "advanced.library.mutex",
  "learned": false,
  "title": "互斥量与作用域锁",
  "standard": "c++11",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "mutex"
  ],
  "knowledge_points": [
    "lock_guard 作用域管理互斥量",
    " unique_lock 查询所有权",
    " 显式解锁"
  ],
  "prerequisites": [
    "basic.08_lifetime.raii"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/thread/mutex.html"
  ]
}
*/

#include <cassert>
#include <mutex>

int main() {
    std::mutex mutex;
    int value = 0;
    {
        // lock_guard 构造时加锁, 离开作用域时自动解锁.
        std::lock_guard<std::mutex> lock(mutex);
        value = 3;
    }
    // unique_lock 额外提供所有权查询和提前 unlock 的接口.
    std::unique_lock<std::mutex> lock(mutex);
    assert(lock.owns_lock() && value == 3);
    lock.unlock();
    assert(!lock.owns_lock());
}

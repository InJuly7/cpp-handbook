/* demo-meta
{
  "id": "advanced.library.mutex",
  "learned": true,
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
    // mutex 互斥量对象. 同一时刻,最多一个线程能持有它
    std::mutex mutex;
    // 多线程访问的共享变量
    int value = 0;
    {
        // lock_guard 构造时加锁, 离开作用域时自动解锁.
        // 用互斥量 mutex 初始化作用域锁对象 lock.
        // 当前线程先锁住约定好的 mutex, 再访问 value
        // 创建作用域锁守卫
        std::lock_guard<std::mutex> lock(mutex);
        // 持锁期间用来访问共享数据的代码叫临界区, 共享变量 value 都是在临界区内安全使用的
        value = 3;
    }
    // unique_lock 额外提供所有权查询和提前 unlock 的接口.
    // 用 mutex 初始化 std::unique_lock 对象 lock.
    // 初始化时调用 mutex.lock() 拿到锁才继续
    // 创建独占锁
    std::unique_lock<std::mutex> lock(mutex);
    assert(lock.owns_lock() && value == 3);
    // 显式解锁.
    lock.unlock();
    assert(!lock.owns_lock());
}

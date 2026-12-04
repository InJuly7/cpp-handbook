/* demo-meta
{
  "id": "advanced.concurrency.atomic_read_modify_write",
  "title": "原子读改写与分步操作",
  "standard": "c++11",
  "section": "concurrency",
  "kind": "library",
  "tags": [
    "concurrency",
    "atomic_read_modify_write"
  ],
  "knowledge_points": [
    "多个独立原子操作不构成一次整体更新",
    "顺序模拟合法交错可展示更新覆盖",
    "fetch_add 将读改写作为一个原子操作",
    "join 后验证多线程计数结果"
  ],
  "prerequisites": [
    "advanced.concurrency.thread_joinable_states"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/atomic/atomic.html"
  ]
}
*/

#include <cassert>
#include <atomic>
#include <thread>

int main() {
    std::atomic<int> value{0};
    // 按一种合法交错顺序模拟两个任务各自执行 load 和 store.
    int first_read = value.load();
    int second_read = value.load();
    value.store(first_read + 1);
    value.store(second_read + 1);
    assert(value.load() == 1);
    value.store(0);
    auto increment = [&value] {
        for (int i = 0; i < 1000; ++i) { value.fetch_add(1, std::memory_order_relaxed); }
    };
    std::thread first(increment);
    std::thread second(increment);
    first.join();
    second.join();
    assert(value.load() == 2000);
}

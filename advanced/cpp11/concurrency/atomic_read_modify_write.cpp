/* demo-meta
{
  "id": "advanced.concurrency.atomic_read_modify_write",
  "learned": false,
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
    "advanced.concurrency.atomic_value_snapshot",
    "advanced.concurrency.thread_start_join"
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
    // 定义 std::atomic<int> 原子对象 value, 用 0 初始化它.
    std::atomic<int> value{0};
    // 按一种合法交错顺序模拟两个任务各自执行 load 和 store.
    int first_read = value.load();
    int second_read = value.load();
    value.store(first_read + 1);
    value.store(second_read + 1);
    assert(value.load() == 1);
    // 前面两个独立的 load/store 丢失了一次更新, 虽然各操作本身都是原子的.
    value.store(0);
    // fetch_add 将读取, 加法和写回合成一次原子操作, 并发更新可全部保留.
    auto increment = [&value] {
        for (int i = 0; i < 1000; ++i) {
            // 调用 value.fetch_add, 以 relaxed 内存序原子地将 value 加 1.
            value.fetch_add(1, std::memory_order_relaxed);
        }
    };
    std::thread first(increment);
    std::thread second(increment);
    first.join();
    second.join();
    assert(value.load() == 2000);
}

/* demo-meta
{
  "id": "advanced.concurrency.atomic_read_modify_write",
  "learned": true,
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
    // 模拟两个任务各加 1 的一种执行顺序. 两个任务先后读取, 都读到 0.
    // 第一个任务写入 0 + 1. 第二个任务仍用自己先前读到的 0, 又写入 1.
    int first_read = value.load();
    int second_read = value.load();
    value.store(first_read + 1);
    value.store(second_read + 1);
    assert(value.load() == 1);

    // 单次 load 和 store 都是原子操作, 分开执行却丢了一次加法. 下面从 0 重新计数.
    value.store(0);
    // 两个线程都按引用访问同一个 value. fetch_add 把读取, 加 1 和写回合成一次原子操作.
    auto increment = [&value] {
        for (int i = 0; i < 1000; ++i) {
            // 这里只累加计数, 用 relaxed 内存序就能保证每次加 1 都生效.
            value.fetch_add(1, std::memory_order_relaxed);
        }
    };
    std::thread first(increment);
    std::thread second(increment);
    first.join();
    second.join();
    // 两次 join 保证主线程在两个线程结束后读取结果; 每次 fetch_add 都原子地累加 1.
    // 两个线程各加了 1000 次, 因此这里读到 2000.
    assert(value.load() == 2000);
}

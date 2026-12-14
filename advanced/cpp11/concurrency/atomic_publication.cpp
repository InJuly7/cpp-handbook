/* demo-meta
{
  "id": "advanced.concurrency.atomic_publication",
  "learned": true,
  "title": "原子标记发布普通数据",
  "standard": "c++11",
  "section": "concurrency",
  "kind": "library",
  "tags": [
    "concurrency",
    "atomic_publication"
  ],
  "knowledge_points": [
    "默认原子读写具有顺序一致性",
    "写入数据后发布就绪标记",
    "读取到就绪标记后安全访问数据",
    "volatile 无法替代此同步协议"
  ],
  "prerequisites": [
    "basic.18_language_topics.volatile_access",
    "advanced.concurrency.atomic_value_snapshot",
    "advanced.concurrency.thread_start_join"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/atomic/memory_order.html"
  ]
}
*/

#include <cassert>
#include <atomic>
#include <thread>

int main() {
    // 实现通过原子变量 ready,让两个线程安全地访问普通变量 payload
    int payload = 0;
    std::atomic<bool> ready{false};
    std::thread producer([&] {
        // 先把 42 写入普通变量 payload,
        // 再通过原子变量 ready 告诉主线程数据已就绪.
        payload = 42;
        ready.store(true);
    });
    // ready.store(true, std::memory_order_seq_cst);
    // 每次循环都重新读取 ready. yield() 只提示调度器让其他线程运行.
    while (!ready.load()) {
        std::this_thread::yield();
    }

    // 如果先执行 ready.store(true), 再执行 payload = 42,
    // 即使主线程读取到 ready == true, 也无法保证 payload 的写入先于读取.
    // 对普通变量 payload 的读写缺少同步, 会产生数据竞争, 导致未定义行为.

    // store 和 load 默认使用顺序一致性内存序. 读到 true 时, 主线程与生产者线程建立同步.
    // 因此主线程在 join() 之前就能安全读到 payload 的值 42.
    int observed = payload;
    producer.join();
    assert(observed == 42);
    // 将 ready 换为 volatile bool 会失去原子操作和线程间同步保证.
}

/* demo-meta
{
  "id": "advanced.concurrency.atomic_publication",
  "learned": false,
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
    int payload = 0;
    std::atomic<bool> ready{false};
    std::thread producer([&] {
        payload = 42;
        // 调用 ready.store(true) 原子写入就绪标记. 默认的顺序一致性内存序发布前面的 payload 写入.
        ready.store(true);
    });
    // 循环调用 ready.load() 原子读取就绪标记, 直到读到 true.
    while (!ready.load()) {
        std::this_thread::yield();
    }
    // load 读到 true 后建立同步, 此时可安全读取普通变量 payload.
    int observed = payload;
    producer.join();
    assert(observed == 42);
    // 将 ready 换为 volatile bool 会失去这里所需的线程间同步.
}

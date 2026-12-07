/* demo-meta
{
  "id": "advanced.library.const_atomic_counter",
  "learned": false,
  "title": "原子计数器记录 const 调用",
  "standard": "c++11",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "const_atomic_counter"
  ],
  "knowledge_points": [
    "mutable 原子变量记录观察次数",
    "fetch_add 原子更新单个计数",
    "relaxed 适合独立统计",
    "join 后验证线程结果和总数"
  ],
  "prerequisites": [
    "advanced.object_model.thread_local",
    "basic.18_language_topics.mutable",
    "advanced.concurrency.atomic_read_modify_write",
    "advanced.object_model.noexcept",
    "advanced.concurrency.thread_start_join"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/atomic/atomic/fetch_add.html"
  ]
}
*/

#include <cassert>
#include <atomic>
#include <thread>

class Observed {
    mutable std::atomic<unsigned> calls_{0};

   public:
    int read() const noexcept {
        // 计数只用于独立统计, relaxed 提供原子更新; 主线程在 join 后核对总数.
        // 调用 calls_.fetch_add, 用 std::memory_order_relaxed 执行原子加 1.
        calls_.fetch_add(1, std::memory_order_relaxed);
        return 7;
    }
    unsigned calls() const noexcept { return calls_.load(std::memory_order_relaxed); }
};
int main() {
    const Observed observed;
    int first = 0, second = 0;
    std::thread a([&] {
        for (int i = 0; i < 100; ++i) {
            first += observed.read();
        }
    });
    std::thread b([&] {
        for (int i = 0; i < 100; ++i) {
            second += observed.read();
        }
    });
    a.join();
    b.join();
    assert(first == 700 && second == 700 && observed.calls() == 200);
}

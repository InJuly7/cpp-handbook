/* demo-meta
{
  "id": "advanced.library.const_atomic_counter",
  "learned": true,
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
    // mutable 允许 const 成员函数 read() 修改 calls_. 两个线程用 fetch_add 给同一个计数器累加.
    mutable std::atomic<unsigned> calls_{0};

   public:
    int read() const noexcept {
        // 每次调用 read() 都给 calls_ 加 1, 返回值始终是 7.
        // 这里只统计次数, 不靠计数器同步其他数据, 因此 fetch_add 使用 relaxed 内存序.
        calls_.fetch_add(1, std::memory_order_relaxed);
        return 7;
    }
    // calls() 只读取当前的调用次数, 不增加计数.
    unsigned calls() const noexcept { return calls_.load(std::memory_order_relaxed); }
};
int main() {
    const Observed observed;
    int first = 0, second = 0;
    // 两个线程共用 observed, 但线程 a 只累加 first, 线程 b 只累加 second.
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
    // 两个线程结束后, 各自的和都是 100 * 7 = 700, 共享的调用次数是 100 + 100 = 200.
    assert(first == 700 && second == 700 && observed.calls() == 200);
}

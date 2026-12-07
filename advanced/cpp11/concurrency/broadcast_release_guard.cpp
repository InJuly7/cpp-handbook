/* demo-meta
{
  "id": "advanced.concurrency.broadcast_release_guard",
  "learned": false,
  "title": "共享事件与异常路径释放等待者",
  "standard": "c++11",
  "section": "concurrency",
  "kind": "library",
  "tags": [
    "concurrency",
    "broadcast_release_guard"
  ],
  "knowledge_points": [
    "shared_future 的独立副本等待同一事件",
    "一次设置释放多个任务",
    "信号守卫先于任务句柄析构",
    "异常路径也发送信号以避免等待环"
  ],
  "prerequisites": [
    "advanced.concurrency.shared_future_results",
    "advanced.concurrency.joining_thread",
    "advanced.concurrency.async_launch_policies",
    "advanced.concurrency.atomic_read_modify_write",
    "advanced.type_system.range_for",
    "advanced.object_model.deleted_functions",
    "advanced.concurrency.promise_future"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/thread/promise.html"
  ]
}
*/

#include <cassert>
#include <atomic>
#include <future>
#include <stdexcept>
#include <vector>

class Release {
    std::promise<void>& signal_;
    bool sent_;

   public:
    explicit Release(std::promise<void>& signal) : signal_(signal), sent_(false) {}
    Release(const Release&) = delete;
    void send() {
        if (!sent_) {
            signal_.set_value();
            sent_ = true;
        }
    }
    ~Release() { send(); }
};
void run(bool interrupt, std::atomic<int>& completed) {
    std::promise<void> signal;
    // 每个任务保存 shared_future 副本, 一次 set_value 同时放行所有等待方.
    // 调用 signal.get_future().share(), 用可复制的 std::shared_future<void> 初始化 ready.
    auto ready = signal.get_future().share();
    std::vector<std::future<void>> tasks;
    tasks.reserve(2);
    // 逆序析构: release 先发信号, 然后 tasks 等待异步任务完成.
    // 用 signal 初始化作用域守卫 release, 让它在析构时发送信号.
    Release release(signal);
    for (int i = 0; i < 2; ++i) {
        tasks.emplace_back(std::async(std::launch::async, [ready, &completed] {
            ready.get();
            completed.fetch_add(1, std::memory_order_relaxed);
        }));
    }
    if (interrupt) {
        throw std::runtime_error("setup interrupted");
    }
    release.send();
    for (auto& result : tasks) {
        result.get();
    }
}
int main() {
    std::atomic<int> completed{0};
    run(false, completed);
    assert(completed.load() == 2);
    completed.store(0);
    bool caught = false;
    try {
        run(true, completed);
    } catch (const std::runtime_error&) {
        caught = true;
    }
    assert(caught && completed.load() == 2);
}

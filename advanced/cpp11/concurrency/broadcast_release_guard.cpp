/* demo-meta
{
  "id": "advanced.concurrency.broadcast_release_guard",
  "learned": true,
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
        // 正常路径和析构函数都会调用 send(). sent_ 保证同一个 promise 只设置一次.
        if (!sent_) {
            signal_.set_value();
            sent_ = true;
        }
    }
    ~Release() { send(); }
};
void run(bool interrupt, std::atomic<int>& completed) {
    std::promise<void> signal;
    // 调用 share() 得到可复制的shared_future 对象 shared_future<void>.
    // 两个任务各持有一份独立的shared_future 对象 ready, 等待同一个信号.
    auto ready = signal.get_future().share();
    std::vector<std::future<void>> tasks;
    tasks.reserve(2);
    // release 定义在 tasks 之后,
    // 离开作用域时先析构 release: 发送信号, 任务解除阻塞,
    // 再析构 tasks, future 析构时等待对应的异步任务完成
    // 这样能先发信号, 再等任务结束.
    Release release(signal);
    for (int i = 0; i < 2; ++i) {
        // 每次调用 std::async 都会创建独立的共享状态, 返回 future<void>.
        // Lambda 执行完成后, 对应的共享状态自动就绪, 无需手动调用 set_value().
        // tasks 保存两个 future<void>, 分别关联两个异步任务的共享状态.
        tasks.emplace_back(std::async(std::launch::async, [ready, &completed] {
            // ready 按值捕获, completed 按引用捕获.
            // 如果 signal 的共享状态尚未就绪, ready.get() 阻塞当前线程.
            // 如果已经就绪, ready.get() 直接返回.
            ready.get();
            // 收到信号后, 每个任务都给同一个原子计数器加 1.
            completed.fetch_add(1, std::memory_order_relaxed);
        }));
    }
    assert(tasks.size() == 2);
    assert(tasks[0].valid() && tasks[1].valid());

    if (interrupt) {
        // run(true, completed) 在这里抛出异常.
        // release 析构时发送信号, 两个任务解除阻塞.
        // 抛出异常后,局部对象 tasks 会自动析构, future 析构时会等待对应的异步任务完成, 无需显式调用 get(), wait()
        throw std::runtime_error("setup interrupted");
    }
    // run(false, completed) 主动发送一次信号, 两个任务解除阻塞
    release.send();
    // 依次调用两个 future 的 get(), 等待对应任务完成.
    // 如果任务抛出异常, get() 会重新抛出该异常.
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
    // 进入 catch 前, tasks 已析构并等到两个任务完成, 所以异常路径的计数也是 2.
    assert(caught && completed.load() == 2);
}

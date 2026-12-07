/* demo-meta
{
  "id": "advanced.concurrency.one_shot_signal",
  "learned": false,
  "title": "void future 传递一次性事件",
  "standard": "c++11",
  "section": "concurrency",
  "kind": "library",
  "tags": [
    "concurrency",
    "one_shot_signal"
  ],
  "knowledge_points": [
    "promise<void> 只发布完成事件",
    "信号可先于接收方等待发生",
    "future 的等待同步信号前的写入",
    "同一个 promise 重复设置会报错"
  ],
  "prerequisites": [
    "advanced.concurrency.thread_start_join",
    "advanced.concurrency.promise_future",
    "advanced.lambdas.lambda_captures",
    "advanced.object_model.move_semantics",
    "basic.11_exceptions.throw_catch",
    "advanced.library.reference_wrapper"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/thread/promise.html"
  ]
}
*/

#include <cassert>
#include <future>
#include <functional>
#include <system_error>
#include <thread>
#include <utility>

int main() {
    // 定义不携带结果值的 std::promise<void> 对象 start, 下方用 get_future() 取得接收信号的 future.
    std::promise<void> start;
    auto signal = start.get_future();
    int result = 0;
    std::thread worker(
        [](std::future<void> ready, int& value) {
            ready.get();
            value = 7;
        },
        std::move(signal),
        std::ref(result));
    // 发送一次就绪事件, 无需携带结果值; get 等待它成为就绪状态.
    start.set_value();
    worker.join();
    assert(result == 7);
    bool caught = false;
    try {
        start.set_value();
    } catch (const std::future_error& error) {
        caught = error.code() == std::make_error_code(std::future_errc::promise_already_satisfied);
    }
    assert(caught);
    std::promise<void> early;
    // 先发信号再取得 future 也可行, 就绪状态保存在共享状态中.
    early.set_value();
    auto already_ready = early.get_future();
    already_ready.get();
    assert(!already_ready.valid());
}

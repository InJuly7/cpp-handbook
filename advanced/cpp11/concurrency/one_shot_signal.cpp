/* demo-meta
{
  "id": "advanced.concurrency.one_shot_signal",
  "learned": true,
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
    // start 是 promise<void>, 只发送一次就绪信号. signal 是接收信号的 future.
    std::promise<void> start;
    auto signal = start.get_future();
    int result = 0;
    // 创建 worker 时移动保存 signal, 调用 Lambda 时再移交给形参 ready.
    // std::ref(result) 让形参 value 引用 main 里的 result.
    std::thread worker(
        [](std::future<void> ready, int& value) {
            // ready.get() 等到信号就绪才返回, 然后通过 value 把 result 改为 7.
            ready.get();
            value = 7;
        },
        std::move(signal),
        std::ref(result));
    // set_value() 发出信号. 主线程等 worker 写完并退出后, 再检查 result.
    start.set_value();
    worker.join();
    assert(result == 7);

    bool caught = false;
    try {
        // 同一个 start 已经发过信号, 再次设置会抛出 future_error.
        start.set_value();
    } catch (const std::future_error& error) {
        caught = error.code() == std::make_error_code(std::future_errc::promise_already_satisfied);
    }
    assert(caught);

    std::promise<void> early;
    // 这次先发信号再取得 future. 共享状态已经就绪, 所以 already_ready.get() 可以直接返回.
    early.set_value();
    auto already_ready = early.get_future();
    already_ready.get();
    assert(!already_ready.valid());
}

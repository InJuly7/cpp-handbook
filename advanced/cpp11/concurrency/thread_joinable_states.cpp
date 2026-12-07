/* demo-meta
{
  "id": "advanced.concurrency.thread_joinable_states",
  "learned": false,
  "title": "线程句柄的可结合状态",
  "standard": "c++11",
  "section": "concurrency",
  "kind": "library",
  "tags": [
    "concurrency",
    "thread_joinable_states"
  ],
  "knowledge_points": [
    "默认构造句柄不可结合",
    "执行完毕的线程在 join 前仍可结合",
    "移动将句柄关联转交目标对象",
    "detach 后通过独立信号等待线程退出"
  ],
  "prerequisites": [
    "advanced.object_model.move_semantics",
    "advanced.concurrency.thread_start_join",
    "advanced.concurrency.promise_future",
    "advanced.lambdas.lambda_captures"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/thread/thread.html",
    "https://en.cppreference.com/w/cpp/thread/promise/set_value_at_thread_exit.html"
  ]
}
*/

#include <cassert>
#include <future>
#include <thread>
#include <utility>

int main() {
    std::thread empty;
    assert(!empty.joinable());
    std::promise<void> exited;
    auto completion = exited.get_future();
    std::thread running([&exited] { exited.set_value_at_thread_exit(); });
    completion.get();
    // 用 running.joinable() 查询 running 是否关联线程. 线程结束后, 直到 join 或 detach 仍保持关联.
    assert(running.joinable());
    // 移动转交线程关联, join 或 detach 则解除当前句柄的关联.
    std::thread moved(std::move(running));
    assert(!running.joinable() && moved.joinable());
    moved.join();
    assert(!moved.joinable());
    std::promise<int> signal;
    auto done = signal.get_future();
    std::thread detached([](std::promise<int> owned) { owned.set_value_at_thread_exit(9); }, std::move(signal));
    // 调用 detached.detach(), 分离所关联的线程.
    detached.detach();
    // detach 后用独立的 future 等待退出信号, 线程持有自己的 promise.
    int value = done.get();
    assert(!detached.joinable() && value == 9);
}

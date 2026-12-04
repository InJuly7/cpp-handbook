/* demo-meta
{
  "id": "advanced.concurrency.thread_joinable_states",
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
    "advanced.concurrency.future_results"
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
    assert(running.joinable());
    std::thread moved(std::move(running));
    assert(!running.joinable() && moved.joinable());
    moved.join();
    assert(!moved.joinable());
    std::promise<int> signal;
    auto done = signal.get_future();
    std::thread detached([](std::promise<int> owned) {
        owned.set_value_at_thread_exit(9);
    }, std::move(signal));
    detached.detach();
    int value = done.get();
    assert(!detached.joinable() && value == 9);
}

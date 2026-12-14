/* demo-meta
{
  "id": "advanced.concurrency.thread_joinable_states",
  "learned": true,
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
    // joinable() 查询线程对象是否还关联着一个线程. 默认构造的 empty 没有关联线程.
    std::thread empty;
    assert(!empty.joinable());
    std::promise<void> exited;
    // completion 类型 std::future<void>
    auto completion = exited.get_future();
    // 在当前线程退出时, 销毁所有拥有线程存储期的对象后, 再令状态就绪
    // 工作线程 running 调用 set_value_at_thread_exit(), 到线程退出时才让 completion 就绪.
    std::thread running([&exited] { exited.set_value_at_thread_exit(); });

    completion.get();
    assert(completion.valid() == false);
    // 工作线程已经执行完, running 仍关联它, 所以 joinable() 仍返回 true.
    assert(running.joinable());
    // 移动构造把这个关联从 running 转交给 moved. 线程对象 running 解除关联
    std::thread moved(std::move(running));
    assert(!running.joinable() && moved.joinable());
    // moved.join() 等待线程执行结束, 并解除关联
    moved.join();
    assert(!moved.joinable());
    std::promise<int> signal;
    // done 类型 std::future<int>
    auto done = signal.get_future();
    // 把 signal 移入新线程, 再传给按值形参 owned. 移动之后 done 和 owned 关联着同一个共享状态
    // 线程退出时, 才让 done 就绪.
    std::thread detached([](std::promise<int> owned) { owned.set_value_at_thread_exit(9); }, std::move(signal));
    // detach() 解除关联, 不等待线程退出. 通过独立的 done.get() 等待退出信号.
    detached.detach();
    assert(!detached.joinable());
    int value = done.get();
    assert(value == 9 && done.valid() == false);
}

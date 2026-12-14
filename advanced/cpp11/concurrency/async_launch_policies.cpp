/* demo-meta
{
  "id": "advanced.concurrency.async_launch_policies",
  "learned": true,
  "title": "显式异步与延迟执行策略",
  "standard": "c++11",
  "section": "concurrency",
  "kind": "library",
  "tags": [
    "concurrency",
    "async_launch_policies"
  ],
  "knowledge_points": [
    "deferred 任务在等待方执行",
    "async 任务在其他线程执行",
    "wait_for 可观察 deferred 状态",
    "策略决定 thread_local 状态所属线程"
  ],
  "prerequisites": [
    "advanced.concurrency.future_results",
    "advanced.object_model.thread_local",
    "advanced.library.duration"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/thread/async.html"
  ]
}
*/

#include <cassert>
#include <chrono>
#include <future>
#include <thread>

// 每个线程各有一份 local_count, 初值都是 0.
thread_local int local_count = 0;
int main() {
    const auto caller = std::this_thread::get_id();
    local_count = 5;
    // std::launch::deferred 让 std::async 先保存任务.
    // 首次调用 get() 或 wait() 时, 由调用该函数的线程执行任务.
    // [caller] 按值保存线程的 ID.
    auto deferred = std::async(std::launch::deferred, [caller] {
        ++local_count;
        return std::this_thread::get_id() == caller;
    });
    // wait_for 等待 0 秒只查询状态, 不启动这个延迟任务, 主线程的 local_count == 5.
    auto status = deferred.wait_for(std::chrono::seconds(0));
    assert(status == std::future_status::deferred && local_count == 5);
    // 主线程调用 get() 时执行任务, 把自己的 local_count 从 5 加到 6, 线程 ID 与 caller 相同.
    bool same_thread = deferred.get();
    assert(same_thread && local_count == 6);

    // 异步任务在另一个线程执行,拥有独立的 local_count
    // std::launch::async 让另一线程执行任务. 它把自己的 local_count 从 0 加到 1.
    auto asynchronous = std::async(std::launch::async, [caller] {
        ++local_count;
        return std::this_thread::get_id() != caller && local_count == 1;
    });
    // 主线程取回任务的判断结果, 主线程的 local_count 仍为 6.
    bool separate_thread = asynchronous.get();
    assert(separate_thread == true && local_count == 6);
}

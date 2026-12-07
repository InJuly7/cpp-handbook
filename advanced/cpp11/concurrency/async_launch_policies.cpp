/* demo-meta
{
  "id": "advanced.concurrency.async_launch_policies",
  "learned": false,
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

thread_local int local_count = 0;
int main() {
    const auto caller = std::this_thread::get_id();
    local_count = 5;
    // 调用 std::async, 对 Lambda 任务指定 std::launch::deferred, 用得到的 future 初始化 deferred.
    auto deferred = std::async(std::launch::deferred, [caller] {
        ++local_count;
        return std::this_thread::get_id() == caller;
    });
    // 计时等待只能观察到 deferred 状态, 真正执行由后面的 get 触发.
    auto status = deferred.wait_for(std::chrono::seconds(0));
    assert(status == std::future_status::deferred && local_count == 5);
    bool same_thread = deferred.get();
    // async 策略使用其他线程, 因而 local_count 取该线程独立的初始值.
    // 调用 std::async, 对另一个 Lambda 任务显式指定 std::launch::async.
    auto asynchronous = std::async(std::launch::async, [caller] {
        ++local_count;
        return std::this_thread::get_id() != caller && local_count == 1;
    });
    bool separate_thread = asynchronous.get();
    assert(same_thread && separate_thread && local_count == 6);
}

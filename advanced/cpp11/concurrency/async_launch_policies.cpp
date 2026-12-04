/* demo-meta
{
  "id": "advanced.concurrency.async_launch_policies",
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
    "advanced.object_model.thread_local"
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
    auto deferred = std::async(std::launch::deferred, [caller] {
        ++local_count;
        return std::this_thread::get_id() == caller;
    });
    auto status = deferred.wait_for(std::chrono::seconds(0));
    assert(status == std::future_status::deferred && local_count == 5);
    bool same_thread = deferred.get();
    auto asynchronous = std::async(std::launch::async, [caller] {
        ++local_count;
        return std::this_thread::get_id() != caller && local_count == 1;
    });
    bool separate_thread = asynchronous.get();
    assert(same_thread && separate_thread && local_count == 6);
}

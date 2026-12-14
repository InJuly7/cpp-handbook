/* demo-meta
{
  "id": "advanced.concurrency.future_deferred_status",
  "learned": true,
  "title": "等待逻辑显式处理延迟状态",
  "standard": "c++11",
  "section": "concurrency",
  "kind": "library",
  "tags": [
    "concurrency",
    "future_deferred_status"
  ],
  "knowledge_points": [
    "定时等待不会启动 deferred 任务",
    "延迟状态使用 get 执行任务",
    "其他状态通过 wait 等待完成",
    "默认策略的具体选择保持自由"
  ],
  "prerequisites": [
    "advanced.concurrency.async_launch_policies",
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

template <class T>
T finish(std::future<T>& result) {
    // 以 0 秒为超时时间调用 wait_for(), 查询当前状态.
    // timeout 表示等待超时,结果尚未就绪, 还需等待,
    // ready 表示结果或异常已经就绪.
    // deferred 延迟任务,尚未启动, 即使反复查询也不会启动任务.
    if (result.wait_for(std::chrono::seconds(0)) == std::future_status::deferred) {
        // 当前线程调用 get(), 执行延迟任务并取回结果.
        return result.get();
    }
    // wait() 等待异步任务完成,直到共享状态(shared state)就绪.
    // get() 从共享状态取结果
    result.wait();
    return result.get();
}
int main() {
    auto deferred = std::async(std::launch::deferred, [] { return 3; });
    // 调用未指定启动策略的 std::async 重载, 允许实现选择异步或延迟执行.
    auto default_policy = std::async([] { return 5; });
    int first = finish(deferred);
    int second = finish(default_policy);
    assert(first == 3 && second == 5);
}

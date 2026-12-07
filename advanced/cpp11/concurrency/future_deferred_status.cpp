/* demo-meta
{
  "id": "advanced.concurrency.future_deferred_status",
  "learned": false,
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
    // 单独处理 deferred, 用 get 启动任务, 其余状态则先 wait 到完成.
    // 以零秒为超时调用 result.wait_for, 检查返回的状态是否为 std::future_status::deferred.
    if (result.wait_for(std::chrono::seconds(0)) == std::future_status::deferred) {
        return result.get();
    }
    result.wait();
    return result.get();
}
int main() {
    auto deferred = std::async(std::launch::deferred, [] { return 3; });
    auto default_policy = std::async([] { return 5; });
    int first = finish(deferred);
    int second = finish(default_policy);
    assert(first == 3 && second == 5);
    // 只轮询 ready 而忽略 deferred 可能永远等不到任务执行.
}

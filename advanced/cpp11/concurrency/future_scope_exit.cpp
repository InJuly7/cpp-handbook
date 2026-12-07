/* demo-meta
{
  "id": "advanced.concurrency.future_scope_exit",
  "learned": false,
  "title": "future 析构与共享状态的来源",
  "standard": "c++11",
  "section": "concurrency",
  "kind": "library",
  "tags": [
    "concurrency",
    "future_scope_exit"
  ],
  "knowledge_points": [
    "async 状态的最后释放等待任务完成",
    "deferred 状态可在未执行时销毁",
    "promise 产生的 future 不隐式等待生产者",
    "通过同步后的数据验证完成而非测量时间"
  ],
  "prerequisites": [
    "advanced.concurrency.async_launch_policies",
    "advanced.concurrency.shared_future_results",
    "advanced.concurrency.promise_future"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/thread/future/~future.html"
  ]
}
*/

#include <cassert>
#include <future>

int main() {
    int completed = 0;
    {
        // 调用异步 future 的 share(), 用返回的 shared_future 初始化 result.
        auto result = std::async(std::launch::async, [&completed] { completed = 7; }).share();
        {
            auto copy = result;
        }
    }
    // 此处最后一个 async 共享状态句柄已经释放, 工作线程完成后才继续.
    assert(completed == 7);
    int deferred_calls = 0;
    {
        auto skipped = std::async(std::launch::deferred, [&deferred_calls] { ++deferred_calls; });
    }
    // deferred 状态在尚未启动时被销毁, 任务体保持未执行.
    assert(deferred_calls == 0);
    std::promise<int> producer;
    {
        auto abandoned = producer.get_future();
    }
    // consumer 已销毁, producer 仍可完成共享状态.
    producer.set_value(9);
}

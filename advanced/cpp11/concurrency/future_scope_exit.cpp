/* demo-meta
{
  "id": "advanced.concurrency.future_scope_exit",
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
    "advanced.concurrency.async_launch_policies"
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
        auto result = std::async(std::launch::async, [&completed] { completed = 7; }).share();
        { auto copy = result; }
    }
    assert(completed == 7);
    int deferred_calls = 0;
    {
        auto skipped = std::async(std::launch::deferred, [&deferred_calls] { ++deferred_calls; });
    }
    assert(deferred_calls == 0);
    std::promise<int> producer;
    { auto abandoned = producer.get_future(); }
    // consumer 已销毁, producer 仍可完成共享状态.
    producer.set_value(9);
}

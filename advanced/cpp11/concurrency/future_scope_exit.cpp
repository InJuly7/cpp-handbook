/* demo-meta
{
  "id": "advanced.concurrency.future_scope_exit",
  "learned": true,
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
        // 指定 launch::async 让另一个线程写入 completed. share() 返回可复制的 shared_future.
        // result 类型 shared_future
        auto result = std::async(std::launch::async, [&completed] { completed = 7; }).share();
        {
            // copy 先析构, 此时 result 还在, 不能据此判断任务已经完成.
            auto copy = result;
        }
    }
    // result 是最后一个持有该异步结果的对象. 它析构返回前, 写入 7 的线程已完成.
    assert(completed == 7);

    int deferred_calls = 0;
    {
        auto skipped = std::async(std::launch::deferred, [&deferred_calls] { ++deferred_calls; });
    }
    // skipped 析构前没有调用 wait() 或 get(), 延迟任务从未启动, 计数仍为 0.
    assert(deferred_calls == 0);

    std::promise<int> producer;
    {
        // abandoned 来自 promise. 它析构时无需等 producer 写入结果 set_value().
        auto abandoned = producer.get_future();
    }
    // 即使接收方已经销毁, producer 仍可写入 9.
    producer.set_value(9);

    /*
     * 错误用法, 不执行:
     * 同一个 promise 只能成功调用一次 get_future(), 先前取得的 future 析构后也不能再次获取.
     * 此代码可以编译, 运行时抛出 std::future_error, 错误码为 future_already_retrieved.
     * GCC 14 / libstdc++ 的 what() 消息示例:
     * std::future_error: Future already retrieved
     * auto consumer = producer.get_future();
     */
}

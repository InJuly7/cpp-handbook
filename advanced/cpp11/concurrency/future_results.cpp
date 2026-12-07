/* demo-meta
{
  "id": "advanced.concurrency.future_results",
  "learned": false,
  "title": "通过 future 获取任务结果和异常",
  "standard": "c++11",
  "section": "concurrency",
  "kind": "library",
  "tags": [
    "concurrency",
    "future_results"
  ],
  "knowledge_points": [
    "async 创建关联任务的共享状态",
    "get 取得一次性结果",
    "任务异常保存并在 get 时重抛",
    "get 之后 future 失去共享状态"
  ],
  "prerequisites": [
    "advanced.lambdas.lambda_captures",
    "basic.11_exceptions.throw_catch",
    "advanced.lambdas.lambda_results"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/thread/async.html"
  ]
}
*/

#include <cassert>
#include <future>
#include <stdexcept>

int main() {
    // 调用 std::async 提交 Lambda 任务, 用返回的 std::future<int> 初始化 answer.
    auto answer = std::async([] { return 6 * 7; });
    assert(answer.valid());
    // get 取得结果并释放此 future 的共享状态, 之后 valid() 为 false.
    // 调用 answer.get(), 用共享状态中的 int 结果初始化 value.
    int value = answer.get();
    assert(value == 42 && !answer.valid());
    auto failed = std::async([]() -> int { throw std::runtime_error("task failed"); });
    bool caught = false;
    // 任务异常先保存在共享状态中, 调用 get 时再重抛给等待方.
    try {
        int ignored = failed.get();
        (void)ignored;
    } catch (const std::runtime_error&) {
        caught = true;
    }
    assert(caught && !failed.valid());
}

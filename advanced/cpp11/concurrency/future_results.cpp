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
    "basic.11_exceptions.throw_catch"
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
    auto answer = std::async([] { return 6 * 7; });
    assert(answer.valid());
    // get 取得结果并释放此 future 的共享状态, 之后 valid() 为 false.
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

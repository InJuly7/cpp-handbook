/* demo-meta
{
  "id": "advanced.concurrency.future_results",
  "learned": true,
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
    // std::async 接收计算 6 * 7 的 Lambda, 返回 future<int> 给 answer.
    // std::async 会创建一个共享状态(shared state),用来保存任务的计算结果或异常.
    // 通过这个共享状态取得任务结果(get)后,解除关联(valid 查询 future 是否仍然关联共享状态)
    // 可能的执行策略:
    // std::launch::async: 启动新线程执行,
    // std::launch::deferred: 首次调用 get() 或 wait() 时执行
    // 任务把结果或异常存入共享状态, answer 用来取得它.
    auto answer = std::async([] { return 6 * 7; });
    // valid() 为 true 只说明 answer 还关联着共享状态, 此时任务可能尚未完成.
    assert(answer.valid());
    // answer.get() 等到结果就绪, 取出 42 后解除关联, 所以不能再取一次.
    int value = answer.get();
    assert(value == 42 && !answer.valid());

    // 这个 Lambda 声明返回 int, 实际执行时抛出异常. 保存到共享状态
    auto failed = std::async([]() -> int { throw std::runtime_error("task failed"); });
    bool caught = false;
    // failed.get() 取出异常, 抛出 runtime_error.
    // 即使没取到整数, failed 也已解除关联.
    try {
        int ignored = failed.get();
        (void)ignored;
    } catch (const std::runtime_error&) {
        caught = true;
    }
    assert(caught && !failed.valid());
}

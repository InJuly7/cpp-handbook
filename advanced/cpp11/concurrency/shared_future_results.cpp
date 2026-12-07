/* demo-meta
{
  "id": "advanced.concurrency.shared_future_results",
  "learned": false,
  "title": "多个 future 读取同一共享结果",
  "standard": "c++11",
  "section": "concurrency",
  "kind": "library",
  "tags": [
    "concurrency",
    "shared_future_results"
  ],
  "knowledge_points": [
    "share 把一次性 future 转为可复制句柄",
    "shared_future 可重复读取结果",
    "结果可以是只可移动类型",
    "get 返回共享状态中结果的 const 引用"
  ],
  "prerequisites": [
    "advanced.library.unique_ptr",
    "advanced.concurrency.promise_future",
    "advanced.metaprogramming.is_same",
    "advanced.type_system.decltype"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/thread/shared_future.html"
  ]
}
*/

#include <cassert>
#include <future>
#include <memory>
#include <type_traits>

int main() {
    std::promise<std::unique_ptr<int>> producer;
    auto once = producer.get_future();
    // share 转交共享状态给可复制句柄, 原 future 随即失效.
    // 调用 once.share(), 用返回的 std::shared_future<std::unique_ptr<int>> 初始化 shared.
    auto shared = once.share();
    auto copy = shared;
    assert(!once.valid());
    producer.set_value(std::unique_ptr<int>(new int(9)));
    static_assert(std::is_same<decltype(shared.get()), const std::unique_ptr<int>&>::value, "shared result reference");
    // shared_future::get 返回共享结果的 const 引用, 多个句柄可重复读取同一结果.
    const auto& first = shared.get();
    const auto& second = copy.get();
    assert(*first == 9 && *second == 9 && first.get() == second.get());
    assert(shared.valid() && copy.valid());
}

/* demo-meta
{
  "id": "advanced.concurrency.forced_async",
  "learned": false,
  "title": "转发参数并固定异步策略",
  "standard": "c++11",
  "section": "concurrency",
  "kind": "library",
  "tags": [
    "concurrency",
    "forced_async"
  ],
  "knowledge_points": [
    "包装函数固定 launch::async",
    "尾置返回类型查询实际 async 结果类型",
    "参数包保留调用方的值类别",
    "std::ref 让 async 保存引用包装器"
  ],
  "prerequisites": [
    "advanced.concurrency.async_launch_policies",
    "advanced.object_model.perfect_forwarding",
    "advanced.metaprogramming.variadic_templates",
    "advanced.metaprogramming.pack_expansion",
    "advanced.library.reference_wrapper"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/thread/async.html"
  ]
}
*/

#include <cassert>
#include <functional>
#include <future>
#include <utility>

template <class F, class... Args>
// 包装器固定 async 策略, 返回类型对应带该策略的实际 std::async 调用.
// 定义 launch, 以固定 std::launch::async 策略的 std::async 调用确定尾置返回类型.
auto launch(F&& function, Args&&... args) -> decltype(std::async(std::launch::async, std::forward<F>(function), std::forward<Args>(args)...)) {
    return std::async(std::launch::async, std::forward<F>(function), std::forward<Args>(args)...);
}
int increment(int& value) { return ++value; }
int main() {
    int value = 7;
    // std::ref 请求引用语义, 让异步调用修改这个已有 value.
    auto result = launch(increment, std::ref(value));
    int returned = result.get();
    assert(value == 8 && returned == 8);
}

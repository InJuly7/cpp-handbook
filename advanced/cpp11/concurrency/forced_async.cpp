/* demo-meta
{
  "id": "advanced.concurrency.forced_async",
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
    "advanced.object_model.perfect_forwarding"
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

template<class F, class... Args>
auto launch(F&& function, Args&&... args)
    -> decltype(std::async(std::launch::async, std::forward<F>(function), std::forward<Args>(args)...)) {
    return std::async(std::launch::async, std::forward<F>(function), std::forward<Args>(args)...);
}
int increment(int& value) { return ++value; }
int main() {
    int value = 7;
    auto result = launch(increment, std::ref(value));
    int returned = result.get();
    assert(value == 8 && returned == 8);
}

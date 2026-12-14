/* demo-meta
{
  "id": "advanced.concurrency.forced_async",
  "learned": true,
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
// launch 接收可调用对象 function 和参数包 args.
// 尾置返回类型: decltype 只推导返回类型, 不启动任务.
auto launch(F&& function, Args&&... args) -> decltype(std::async(std::launch::async, std::forward<F>(function), std::forward<Args>(args)...)) {
    // std::forward 按原来的值类别把 function 和 args 中的各个实参转发给 std::async.
    // std::async 的第 2 个实参是要调用的函数, 后面的实参按顺序传给它.
    // 指定 std::launch::async 后, 在新线程中调用 increment(value), 异步执行.
    return std::async(std::launch::async, std::forward<F>(function), std::forward<Args>(args)...);
}
int increment(int& value) { return ++value; }
int main() {
    int value = 7;
    // function 对应 increment, args 里有 std::ref(value) 返回的引用包装器.
    // std::async 保存这个包装器. 调用 increment 时, 它的 int& 形参绑定到 main 里的 value.
    // result 的类型是 std::future<int>
    auto result = launch(increment, std::ref(value));
    // increment 把 value 从 7 加到 8 并返回 8.
    int returned = result.get();
    assert(value == 8 && returned == 8);
}

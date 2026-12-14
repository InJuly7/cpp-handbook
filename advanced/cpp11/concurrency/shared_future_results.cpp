/* demo-meta
{
  "id": "advanced.concurrency.shared_future_results",
  "learned": true,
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
    // once 的类型是 std::future<std::unique_ptr<int>>.
    auto once = producer.get_future();
    // once.share() 把共享状态转交给 shared, 此后 once.valid() 为 false.
    // shared 的类型是 std::shared_future<std::unique_ptr<int>>.
    // shared_future 可复制, 多个对象能关联同一个共享状态.
    auto shared = once.share();
    assert(!once.valid());
    // 复制 shared_future 后, shared 和 copy 关联同一个结果, 无需拷贝 unique_ptr.
    auto copy = shared;
    assert(copy.valid() == true && shared.valid() == true);
    // producer 把管理整数 9 的 unique_ptr 移入共享状态.
    producer.set_value(std::unique_ptr<int>(new int(9)));
    static_assert(std::is_same<decltype(shared.get()), const std::unique_ptr<int>&>::value, "shared result reference");
    assert(shared.valid() == true);
    // shared.get() 和 copy.get() 都返回同一个 unique_ptr 的 const 引用.
    // 读取结果后继续保留关联, 可重复读取共享状态
    const auto& first = shared.get();
    const auto& second = copy.get();
    assert(shared.valid() && copy.valid());
    // 这里 first.get() 调用的是 unique_ptr 的 get(), 取得它保存的 int*.
    assert(*first == 9 && *second == 9 && first.get() == second.get());
    assert(shared.valid() && copy.valid());
}

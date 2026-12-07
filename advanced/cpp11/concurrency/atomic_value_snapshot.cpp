/* demo-meta
{
  "id": "advanced.concurrency.atomic_value_snapshot",
  "learned": false,
  "title": "原子对象与普通数值快照",
  "standard": "c++11",
  "section": "concurrency",
  "kind": "library",
  "tags": [
    "concurrency",
    "atomic_value_snapshot"
  ],
  "knowledge_points": [
    "atomic 对象本身不可拷贝或移动",
    "load 返回普通值",
    "用读取结果构造另一个独立原子对象",
    "store 单独发布新值"
  ],
  "prerequisites": [
    "advanced.type_system.auto_deduction",
    "advanced.metaprogramming.type_traits",
    "advanced.concurrency.atomic_read_modify_write"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/atomic/atomic.html"
  ]
}
*/

#include <cassert>
#include <atomic>
#include <type_traits>

int main() {
    std::atomic<int> source{4};
    static_assert(!std::is_copy_constructible<std::atomic<int>>::value, "noncopyable object");
    static_assert(!std::is_move_constructible<std::atomic<int>>::value, "nonmovable object");
    // load 得到普通 int 快照, 与原 atomic 对象分别保存状态.
    // 调用 source.load() 进行原子读取, 用返回的 int 初始化 snapshot.
    auto snapshot = source.load();
    static_assert(std::is_same<decltype(snapshot), int>::value, "plain value");
    // 用普通值构造独立 atomic, 后续修改 source 保留 target 的原值.
    std::atomic<int> target(snapshot);
    source.store(9);
    assert(snapshot == 4 && target.load() == 4);
    target.store(source.load());
    assert(target.load() == 9);
}

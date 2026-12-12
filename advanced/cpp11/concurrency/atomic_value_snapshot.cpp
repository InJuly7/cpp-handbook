/* demo-meta
{
  "id": "advanced.concurrency.atomic_value_snapshot",
  "learned": true,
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
    "advanced.metaprogramming.type_traits"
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
    // 原子对象本身既不能拷贝构造也不能移动构造, 可以单独读取它保存的值.
    static_assert(!std::is_copy_constructible<std::atomic<int>>::value, "noncopyable object");
    static_assert(!std::is_move_constructible<std::atomic<int>>::value, "nonmovable object");
    // source.load() 原子地读取当前值 4. auto 推导出 snapshot 的类型是普通 int.
    auto snapshot = source.load();
    static_assert(std::is_same<decltype(snapshot), int>::value, "plain value");
    // 用 snapshot 的值 4 初始化另一个独立的原子对象 target.
    std::atomic<int> target(snapshot);

    // source.store(9) 只把 9 写入 source. snapshot 和 target 仍为 4.
    source.store(9);
    assert(snapshot == 4 && target.load() == 4);
    // 先从 source 读出 9, 再把 9 写入 target. 这是两次独立的原子操作.
    target.store(source.load());
    assert(target.load() == 9);
}

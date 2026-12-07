/* demo-meta
{
  "id": "advanced.metaprogramming.declval",
  "learned": false,
  "title": "declval 用于未求值表达式",
  "standard": "c++11",
  "section": "metaprogramming",
  "kind": "language",
  "tags": [
    "metaprogramming",
    "declval"
  ],
  "knowledge_points": [
    "为不可默认构造类型生成表达式",
    " decltype 查询成员调用结果",
    " declval 只用于未求值上下文"
  ],
  "prerequisites": [
    "advanced.type_system.decltype",
    "basic.07_classes.constructor",
    "advanced.type_system.type_aliases",
    "advanced.metaprogramming.is_same"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/utility/declval.html"
  ]
}
*/

#include <cassert>
#include <utility>
#include <type_traits>

struct Item {
    explicit Item(int) {}
    double value() const { return 0.5; }
};
int main() {
    // declval 在未求值上下文中提供假想引用, 无需实际构造 Item 就能查询成员结果类型.
    // 用 decltype 查询 std::declval<const Item&>().value() 的结果类型, 定义别名 Result.
    using Result = decltype(std::declval<const Item&>().value());
    static_assert(std::is_same<Result, double>::value, "member result");
    Item item(3);
    assert(item.value() == 0.5);
}

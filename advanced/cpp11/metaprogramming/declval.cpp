/* demo-meta
{
  "id": "advanced.metaprogramming.declval",
  "learned": true,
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
    // std::declval<const Item&>() 中, std::declval 是函数模板名, const Item& 是类型模板实参.
    // 空括号 () 表示没有函数实参, 此次调用的返回类型是 const Item&.
    // .value() 表示在这个调用表达式上调用 Item 的 const 成员函数 value(), 返回类型是 double.
    // decltype 取整个表达式的结果类型, 将 Result 定义为 double 的别名.
    // decltype 中的两个调用表达式都不会真正执行, 因此无需构造 Item.
    using Result = decltype(std::declval<const Item&>().value());
    static_assert(std::is_same<Result, double>::value, "member result");
    Item item(3);
    assert(item.value() == 0.5);
}

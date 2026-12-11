/* demo-meta
{
  "id": "advanced.metaprogramming.integral_constant",
  "learned": true,
  "title": "integral_constant 把值编码为类型",
  "standard": "c++11",
  "section": "metaprogramming",
  "kind": "language",
  "tags": [
    "metaprogramming",
    "integral_constant"
  ],
  "knowledge_points": [
    "value 暴露编译期常量",
    " 不同常量形成不同类型",
    " 用 true_type 与 false_type 做标签分派"
  ],
  "prerequisites": [
    "advanced.type_system.type_aliases",
    "basic.04_functions.overloading",
    "advanced.metaprogramming.is_same"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/types/integral_constant.html"
  ]
}
*/

#include <cassert>
#include <type_traits>

int select(std::true_type) { return 1; }
int select(std::false_type) { return 2; }
int main() {
    // 把常量编码进类型, value 可读出数值, 不同常量可用于区分重载.
    // 将承载整数常量 3 的类型 std::integral_constant<int, 3> 命名为 Count.
    using Count = std::integral_constant<int, 3>;
    static_assert(Count::value == 3, "encoded constant");
    static_assert(!std::is_same<Count, std::integral_constant<int, 4>>::value, "distinct types");
    // 把 true/false 编码进类型
    assert(select(std::true_type{}) == 1);
    assert(select(std::false_type{}) == 2);
    static_assert(std::is_same<std::true_type::value_type, bool>::value, "true_type value type");
    assert(std::true_type::value == true);
    static_assert(std::is_same<decltype(std::true_type::value), const bool>::value, "value is const bool");
}

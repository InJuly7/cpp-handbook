/* demo-meta
{
  "id": "advanced.metaprogramming.auto_nttp",
  "learned": true,
  "title": "auto 非类型模板参数",
  "standard": "c++17",
  "section": "metaprogramming",
  "kind": "language",
  "tags": [
    "metaprogramming",
    "auto_nttp"
  ],
  "knowledge_points": [
    "推导非类型参数的类型",
    " 用整数与布尔值实例化",
    " 常量的类型和值都参与模板身份"
  ],
  "prerequisites": [
    "basic.10_templates.non_type_parameter",
    "advanced.type_system.auto_deduction"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/template_parameters.html"
  ]
}
*/

#include <cassert>
#include <type_traits>

// 非类型参数的类型也由实参推导, 整数 1 与布尔 true 因类型不同而形成不同实例.
template <auto Value>
struct Constant {
    static constexpr auto value = Value;
};
int main() {
    static_assert(Constant<3>::value == 3, "integer parameter");
    static_assert(Constant<true>::value, "boolean parameter");
    static_assert(std::is_same<decltype(Constant<true>::value), const bool>::value, "deduced bool");
    static_assert(std::is_same<decltype(Constant<1>::value), const int>::value, "deduced int");
    static_assert(!std::is_same<Constant<1>, Constant<true>>::value, "different argument types");
}

/* demo-meta
{
  "id": "advanced.metaprogramming.variadic_templates",
  "learned": true,
  "title": "可变参数模板与参数包大小",
  "standard": "c++11",
  "section": "metaprogramming",
  "kind": "language",
  "tags": [
    "metaprogramming",
    "variadic_templates",
    "sizeof_pack"
  ],
  "knowledge_points": [
    "类型参数包",
    " sizeof... 查询包大小",
    " 空包与多个类型实例化"
  ],
  "prerequisites": [
    "basic.10_templates.class_template",
    "advanced.constant_evaluation.constexpr_function"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/parameter_pack.html"
  ]
}
*/

#include <cassert>

// 声明了一个能接收零个或多个类型模板参数包 Ts.
template <class... Ts>
// Ts 是可含零个或多个类型的参数包, sizeof... 取得包中类型个数.
struct Types {
    // 用 sizeof...(Ts) 查询包中类型的个数, 初始化静态 constexpr 成员 count.
    static constexpr unsigned count = sizeof...(Ts);
};
int main() {
    static_assert(Types<>::count == 0, "empty pack");
    static_assert(Types<int, double, char>::count == 3, "three types");
}

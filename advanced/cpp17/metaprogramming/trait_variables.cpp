/* demo-meta
{
  "id": "advanced.metaprogramming.trait_variables",
  "learned": false,
  "title": "标准类型萃取的 _v 常量",
  "standard": "c++17",
  "section": "metaprogramming",
  "kind": "language",
  "tags": [
    "metaprogramming",
    "trait_variables"
  ],
  "knowledge_points": [
    "标准 _v 形式直接取得布尔值",
    " is_same_v 比较类型",
    " tuple_size_v 取得元素数量"
  ],
  "prerequisites": [
    "advanced.metaprogramming.variable_templates",
    "advanced.library.std_tuple"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/types/is_same.html"
  ]
}
*/

#include <cassert>
#include <type_traits>
#include <tuple>

int main() {
    // 标准 _v 变量模板直接给出 ::value 的值, 与返回类型的 _t 别名分开使用.
    static_assert(std::is_integral_v<int>, "integer trait");
    static_assert(std::is_same_v<int, int>, "same type");
    static_assert(!std::is_same_v<int, double>, "different type");
    static_assert(std::tuple_size_v<std::tuple<int, double>> == 2, "tuple size");
}

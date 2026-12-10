/* demo-meta
{
  "id": "advanced.metaprogramming.type_traits",
  "learned": true,
  "title": "标准类型萃取",
  "standard": "c++11",
  "section": "metaprogramming",
  "kind": "language",
  "tags": [
    "metaprogramming",
    "type_traits"
  ],
  "knowledge_points": [
    "类型条件的 value",
    " remove_reference 去掉引用",
    " decay 将数组类型退化为指针"
  ],
  "prerequisites": [
    "basic.10_templates.dependent_typename",
    "advanced.constant_evaluation.static_assert",
    "basic.04_functions.reference_parameters",
    "basic.05_arrays.array",
    "advanced.type_system.type_aliases",
    "advanced.metaprogramming.is_same"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/types/is_same.html"
  ]
}
*/

#include <cassert>
#include <type_traits>

int main() {
    // 用 std::is_integral<int>::value 查询 int 是否为整数类型.
    static_assert(std::is_integral<int>::value, "integer");
    static_assert(!std::is_integral<double>::value, "floating point");
    // 类型变换通过 ::type 给出结果; remove_reference 去引用, decay 将数组类型退化为指针.
    // 将 std::remove_reference<int&> 的结果类型命名为 Value.
    using Value = std::remove_reference<int&>::type;
    using Pointer = std::decay<int[3]>::type;
    static_assert(std::is_same<Value, int>::value, "remove reference");
    static_assert(std::is_same<Pointer, int*>::value, "array decay");
}

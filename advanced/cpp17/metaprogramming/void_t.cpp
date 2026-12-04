/* demo-meta
{
  "id": "advanced.metaprogramming.void_t",
  "learned": false,
  "title": "void_t 检测嵌套类型",
  "standard": "c++17",
  "section": "metaprogramming",
  "kind": "language",
  "tags": [
    "metaprogramming",
    "void_t"
  ],
  "knowledge_points": [
    "void_t 把有效类型映射为 void",
    " 部分特化进行检测",
    " 缺少成员时回退主模板"
  ],
  "prerequisites": [
    "basic.10_templates.specialization",
    "advanced.metaprogramming.integral_constant"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/types/void_t.html"
  ]
}
*/

#include <cassert>
#include <type_traits>
#include <vector>

template <class T, class = void>
struct has_value_type : std::false_type {};
template <class T>
// 嵌套类型有效时 void_t 映射为 void 并匹配偏特化, 否则回退主模板.
struct has_value_type<T, std::void_t<typename T::value_type>> : std::true_type {};
int main() {
    static_assert(has_value_type<std::vector<int>>::value, "nested type exists");
    static_assert(!has_value_type<int>::value, "fallback specialization");
}

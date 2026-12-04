/* demo-meta
{
  "id": "advanced.metaprogramming.trait_aliases",
  "learned": false,
  "title": "类型萃取的 _t 别名",
  "standard": "c++14",
  "section": "metaprogramming",
  "kind": "language",
  "tags": [
    "metaprogramming",
    "trait_aliases"
  ],
  "knowledge_points": [
    "remove_reference_t 简化 type 访问",
    " conditional_t 按条件选类型",
    " enable_if_t 表达约束"
  ],
  "prerequisites": [
    "advanced.metaprogramming.enable_if",
    "advanced.metaprogramming.conditional_type"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/types/enable_if.html"
  ]
}
*/

#include <cassert>
#include <type_traits>

template <class T>
std::enable_if_t<std::is_integral<T>::value, T> twice(T value) {
    return value * 2;
}
int main() {
    // 标准 _t 别名直接命名萃取结果类型, 等价于原形式的 ::type.
    using Value = std::remove_reference_t<int&>;
    using Chosen = std::conditional_t<true, double, int>;
    static_assert(std::is_same<Value, int>::value, "reference removed");
    static_assert(std::is_same<Chosen, double>::value, "selected type");
    assert(twice(3) == 6);
}

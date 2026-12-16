/* demo-meta
{
  "id": "advanced.metaprogramming.trait_aliases",
  "learned": true,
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

// 用 std::enable_if_t 限制 twice 的候选范围. T 是整数类型时返回 T, 否则替换失败.
// 调用 twice(3) 时, T 推导为 int, 所以 std::is_integral<int>::value 为 true.
template <class T>
std::enable_if_t<std::is_integral<T>::value, T> twice(T value) {
    return value * 2;
}

int main() {
    // std::remove_reference_t<int&> 是 std::remove_reference<int&>::type 的简写, 得到 int.
    using Value = std::remove_reference_t<int&>;
    // 条件为 true, std::conditional_t 选中 double, 所以 Chosen 是 double 的别名.
    using Chosen = std::conditional_t<true, double, int>;
    static_assert(std::is_same<Value, int>::value, "reference removed");
    static_assert(std::is_same<Chosen, double>::value, "selected type");
    assert(std::is_integral<int>::value == true);
    assert(twice(3) == 6);
}

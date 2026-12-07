/* demo-meta
{
  "id": "advanced.object_model.reference_collapsing",
  "learned": false,
  "title": "引用折叠的四种组合与应用",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "reference_collapsing"
  ],
  "knowledge_points": [
    "存在左值引用时折叠为左值引用",
    "两个右值引用折叠为右值引用",
    "别名和 decltype 组合也适用折叠",
    "折叠后的 T&& 支持条件转发"
  ],
  "prerequisites": [
    "advanced.object_model.forwarding_references",
    "advanced.type_system.type_aliases",
    "advanced.type_system.auto_deduction",
    "advanced.object_model.noexcept",
    "advanced.metaprogramming.type_traits"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/reference.html"
  ]
}
*/

#include <cassert>
#include <type_traits>

using Left = int&;
using Right = int&&;
template <class T>
using Ref = T&&;
// T 为 int& 时 T&& 折叠为 int&, T 为 int 时保留 int&&, 据此还原类别.
template <class T>
T&& forward_named(typename std::remove_reference<T>::type& value) noexcept {
    return static_cast<T&&>(value);
}
int category(int&) { return 1; }
int category(int&&) { return 2; }
template <class T>
int relay(T&& value) {
    return category(forward_named<T>(value));
}
int main() {
    // 检查 Left 和 Right 分别与 & 或 && 组合后的类型; 两项都是 && 时结果才是 int&&.
    static_assert(std::is_same<Left&, int&>::value, "left and left");
    static_assert(std::is_same<Left&&, int&>::value, "left and right");
    static_assert(std::is_same<Right&, int&>::value, "right and left");
    static_assert(std::is_same<Right&&, int&&>::value, "right and right");
    static_assert(std::is_same<Ref<Left>, int&>::value, "alias template");
    int value = 3;
    auto&& alias = value;
    static_assert(std::is_same<decltype(alias)&&, int&>::value, "decltype collapse");
    assert(relay(value) == 1 && relay(4) == 2);
    // forward_named 仅展示具名形参的折叠过程, std::forward 还有其他重载和约束.
}

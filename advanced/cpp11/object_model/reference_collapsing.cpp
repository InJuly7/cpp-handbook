/* demo-meta
{
  "id": "advanced.object_model.reference_collapsing",
  "learned": true,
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

int category(int&) { return 1; }
int category(int&&) { return 2; }

// T 为 int& 时 T&& 折叠为 int&,
// T 为 int 时保留 int&&, 据此还原类别.
template <class T>
// T: int& std::remove_reference<T>::type& --> int&
// T: int std::remove_reference<T>::type& --> int&
T&& forward_named(typename std::remove_reference<T>::type& value) noexcept {
    // value 的形参类型在这两种情况下都是 int&.
    // T 为 int 时, 转换目标是 int&&, 结果是右值.
    // T 为 int& 时, 转换目标折叠为 int&, 结果是左值.
    return static_cast<T&&>(value);
}

template <class T>
int relay(T&& value) {
    return category(forward_named<T>(value));
}

int main() {
    // 引用折叠
    // 检查 Left 和 Right 分别与 & 或 && 组合后的类型; (int&&)&& 时结果才是 int&&.
    static_assert(std::is_same<Left&, int&>::value, "left and left");
    static_assert(std::is_same<Left&&, int&>::value, "left and right");
    static_assert(std::is_same<Right&, int&>::value, "right and left");
    static_assert(std::is_same<Right&&, int&&>::value, "right and right");
    static_assert(std::is_same<Ref<Left>, int&>::value, "alias template");
    // std::remove_reference<int&>::type, std::remove_reference<int&&>::type --> int
    static_assert(std::is_same<std::remove_reference<Left>::type, int>::value, "remove Left");
    static_assert(std::is_same<std::remove_reference<Right>::type, int>::value, "remove Right");
    static_assert(std::is_same<std::remove_reference<Left>::type&, int&>::value, "remove Left then add &");
    static_assert(std::is_same<std::remove_reference<Right>::type&, int&>::value, "remove Right then add &");

    int value = 3;
    // value 是 int 类型的左值, auto 推导为 int&,
    // 代入 auto&& 后折叠为 int&, 所以 alias 的声明类型是 int&.
    auto&& alias = value;
    // 转发引用推导, 表达式 3 是 int 类型的右值, auto 推导为 int, auto&& --> int&&
    auto&& alias_ = 3;
    assert(alias_ == 3);

    // 引用折叠: decltype(alias)&& --> (int&)&& --> int&
    static_assert(std::is_same<decltype(alias)&&, int&>::value, "decltype collapse");
    // relay(value): 实参 value 是 int 类型的左值, T 推导为 int&, 形参 T&& 折叠为 int&.
    // relay(4): 实参 4 是 int 类型的纯右值, T 推导为 int, 代入后形参类型为 int&&.
    assert(relay(value) == 1 && relay(4) == 2);
    // forward_named 仅展示具名形参的折叠过程, std::forward 还有其他重载和约束.


}

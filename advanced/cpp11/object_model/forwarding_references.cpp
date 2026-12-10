/* demo-meta
{
  "id": "advanced.object_model.forwarding_references",
  "learned": true,
  "title": "转发引用与引用折叠",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "forwarding_references"
  ],
  "knowledge_points": [
    "T&& 接收左值与右值",
    " 左值实参推导 T 为引用",
    " 引用折叠保持左值"
  ],
  "prerequisites": [
    "basic.10_templates.function_template",
    "basic.04_functions.reference_parameters",
    "advanced.type_system.type_aliases",
    "advanced.object_model.value_categories",
    "advanced.metaprogramming.type_traits"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/reference.html"
  ]
}
*/

#include <cassert>
#include <type_traits>

template <class T>
// 这里 T 参与推导, T&& 是转发引用; 同一个形参,传左值进来就变成 int&,传右值进来就变成 int&&.
// 定义 receives_lvalue, 形参类型 T&& 随调用推导, 在这里是转发引用.
bool receives_lvalue(T&&) {
    return std::is_lvalue_reference<T>::value;
}
int main() {
    int value = 3;
    // 用左值 value 调用 receives_lvalue, 推导 T 为 int&;
    bool from_lvalue = receives_lvalue(value);
    // T --> int, 形参 T&& --> int&&
    bool from_rvalue = receives_lvalue(3);
    // 引用折叠中只要出现 &, 最终结果就是左值引用, (int&)&& --> int&
    using Lvalue = int&;
    static_assert(std::is_same<Lvalue&&, int&>::value, "reference collapsing");
    assert(from_lvalue && !from_rvalue);
}

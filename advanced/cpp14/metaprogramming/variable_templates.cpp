/* demo-meta
{
  "id": "advanced.metaprogramming.variable_templates",
  "learned": true,
  "title": "变量模板",
  "standard": "c++14",
  "section": "metaprogramming",
  "kind": "language",
  "tags": [
    "metaprogramming",
    "variable_templates"
  ],
  "knowledge_points": [
    "按类型参数定义变量",
    " constexpr 变量模板作为编译期条件",
    " 自定义 _v 名称"
  ],
  "prerequisites": [
    "advanced.metaprogramming.type_traits",
    "advanced.constant_evaluation.constexpr_function"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/variable_template.html"
  ]
}
*/

#include <cassert>
#include <type_traits>

// 定义变量模板 is_pointer_v, 用 std::is_pointer<T>::value 初始化对应的 bool 常量.
template <class T>
constexpr bool is_pointer_v = std::is_pointer<T>::value;

int main() {
    // is_pointer_v<int*> 和 is_pointer_v<int> 是两个常量, 可直接用作编译期条件.
    static_assert(is_pointer_v<int*>, "pointer");
    static_assert(!is_pointer_v<int>, "not pointer");

    // const 修饰所指的 int, const int* 仍是指针类型.
    bool result = is_pointer_v<const int*>;
    assert(result);

    // int const* 与 const int* 写法等价, const 都修饰所指的 int.
    bool result_ = is_pointer_v<int const*>;
    assert(result_);
}

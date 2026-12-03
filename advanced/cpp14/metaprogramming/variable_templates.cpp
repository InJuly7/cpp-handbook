/* demo-meta
{
  "id": "advanced.metaprogramming.variable_templates",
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

template<class T>
constexpr bool is_pointer_v = std::is_pointer<T>::value;
int main() {
    static_assert(is_pointer_v<int*>, "pointer");
    static_assert(!is_pointer_v<int>, "not pointer");
    bool result = is_pointer_v<const int*>;
    assert(result);
}

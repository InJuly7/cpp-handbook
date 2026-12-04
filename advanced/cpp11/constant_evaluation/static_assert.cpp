/* demo-meta
{
  "id": "advanced.constant_evaluation.static_assert",
  "learned": false,
  "title": "static_assert 编译期断言",
  "standard": "c++11",
  "section": "constant_evaluation",
  "kind": "language",
  "tags": [
    "constant_evaluation",
    "static_assert"
  ],
  "knowledge_points": [
    "常量表达式断言",
    " 类型条件断言",
    " 诊断消息"
  ],
  "prerequisites": [
    "advanced.metaprogramming.type_traits",
    "basic.10_templates.non_type_parameter"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/static_assert.html"
  ]
}
*/

#include <cassert>
#include <type_traits>

template <class T, unsigned N>
struct Fixed {
    // 实例化时在编译期检查条件, 失败则给出指定的诊断文本.
    static_assert(N > 0, "size must be positive");
    static_assert(std::is_integral<T>::value, "integer elements required");
    T values[N];
};
int main() {
    Fixed<int, 3> fixed = {{1, 2, 3}};
    assert(fixed.values[2] == 3);
    // Fixed<double, 0> invalid; // 编译期约束失败.
}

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
    // 写出静态断言, 条件为 N > 0, 诊断消息为 "size must be positive".
    static_assert(N > 0, "size must be positive");
    static_assert(std::is_integral<T>::value, "integer elements required");
    T values[N];
};
int main() {
    Fixed<int, 3> fixed = {{1, 2, 3}};
    assert(fixed.values[2] == 3);
    /*
     * 错误用法, 不执行:
     * double 和大小 0 同时违反两个 static_assert 条件, 且标准 C++ 不允许零长度数组.
     * GCC 14 诊断示例:
     * static assertion failed: size must be positive
     * static assertion failed: integer elements required
     * ISO C++ forbids zero-size array [-Wpedantic]
     * zero-size array member 'Fixed<double, 0>::values' in an otherwise empty 'struct Fixed<double, 0>' [-Wpedantic]
     * Fixed<double, 0> invalid;
     */
}

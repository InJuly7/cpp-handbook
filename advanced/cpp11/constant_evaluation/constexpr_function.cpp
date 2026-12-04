/* demo-meta
{
  "id": "advanced.constant_evaluation.constexpr_function",
  "learned": false,
  "title": "constexpr 常量与函数",
  "standard": "c++11",
  "section": "constant_evaluation",
  "kind": "language",
  "tags": [
    "constant_evaluation",
    "constexpr_function"
  ],
  "knowledge_points": [
    "constexpr 变量",
    " 单返回语句的 constexpr 函数",
    " 同一函数也接收运行时值"
  ],
  "prerequisites": [
    "basic.01_values.constants",
    "basic.04_functions.value_parameters"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/constexpr.html"
  ]
}
*/

#include <cassert>

constexpr int square(int value) { return value * value; }
int main() {
    // constexpr 变量要求常量表达式初值, 同一个 constexpr 函数也可接收运行期实参.
    constexpr int area = square(3);
    static_assert(area == 9, "compile-time result");
    int input = 4;
    int result = square(input);
    assert(result == 16);
}

/* demo-meta
{
  "id": "advanced.constant_evaluation.constexpr_function",
  "learned": true,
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
    "basic.04_functions.value_parameters",
    "advanced.constant_evaluation.static_assert"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/constexpr.html"
  ]
}
*/

#include <cassert>

// 定义 constexpr 函数 square, 形参和返回类型均为 int.
// 修饰函数: square 函数可以参与编译期求值, 也可以接受运行时的值
constexpr int square(int value) { return value * value; }
int main() {
    // constexpr 变量要求常量表达式初值, 同一个 constexpr 函数也可接收运行期实参.
    // 用 square(3) 的常量表达式结果初始化 constexpr int 对象 area.
    constexpr int area = square(3);
    static_assert(area == 9, "compile-time result");
    int input = 4;
    int result = square(input);
    assert(result == 16);
}

/* demo-meta
{
  "id": "advanced.constant_evaluation.constexpr_recursion",
  "learned": true,
  "title": "constexpr 递归计算",
  "standard": "c++11",
  "section": "constant_evaluation",
  "kind": "language",
  "tags": [
    "constant_evaluation",
    "constexpr_recursion"
  ],
  "knowledge_points": [
    "单返回表达式中的条件递归",
    "递归终止条件",
    "编译期常量结果",
    "运行期实参调用同一函数"
  ],
  "prerequisites": [
    "advanced.constant_evaluation.constexpr_function",
    "basic.04_functions.recursion"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/constexpr.html"
  ]
}
*/

#include <cassert>

constexpr unsigned int digit_sum(unsigned int value) {
    // 用单个条件表达式递归, 满足 C++11 constexpr 函数体的要求.
    // 以 value < 10u 为终止条件, 否则将个位数字加到 digit_sum(value / 10u) 的结果上.
    return value < 10u ? value : value % 10u + digit_sum(value / 10u);
}
int main() {
    // static_assert 要求条件是编译期常量表达式
    static_assert(digit_sum(0) == 0, "termination case");
    static_assert(digit_sum(456) == 15, "recursive constant result");
    // 用运行期实参调用同一函数
    unsigned int input = digit_sum(456);
    assert(digit_sum(input) == 6);
}

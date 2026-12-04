/* demo-meta
{
  "id": "basic.02_operators.unsigned_arithmetic",
  "learned": false,
  "title": "无符号运算与模转换",
  "standard": "c++98",
  "section": "02_operators",
  "kind": "language",
  "tags": [
    "operators",
    "unsigned_arithmetic"
  ],
  "knowledge_points": [
    "无符号加法按值域取模",
    "零减一得到最大无符号值",
    "负整数转无符号类型",
    "通过 numeric_limits 查询边界"
  ],
  "prerequisites": [
    "basic.02_operators.arithmetic",
    "basic.16_utilities.numeric_limits"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/operator_arithmetic.html"
  ]
}
*/

#include <cassert>
#include <limits>

int main() {
    const unsigned int maximum = std::numeric_limits<unsigned int>::max();
    unsigned int wrapped = maximum;
    // 无符号运算按 max() + 1 取模: 最大值加 1 回到 0.
    wrapped += 1u;
    unsigned int below_zero = 0u;
    below_zero -= 1u;
    assert(wrapped == 0u);
    assert(below_zero == maximum);
    // 负整数转无符号类型也按同一模数取模, -1 对应最大值.
    assert(static_cast<unsigned int>(-1) == maximum);
}

/* demo-meta
{
  "id": "advanced.constant_evaluation.digit_separators",
  "learned": false,
  "title": "数字分隔符",
  "standard": "c++14",
  "section": "constant_evaluation",
  "kind": "language",
  "tags": [
    "constant_evaluation",
    "digit_separators"
  ],
  "knowledge_points": [
    "单引号分隔数字",
    " 十进制分组",
    " 十六进制分组",
    " 分隔符保持数值不变"
  ],
  "prerequisites": [
    "basic.01_values.literals"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/integer_literal.html"
  ]
}
*/

#include <cassert>

int main() {
    // 数字间的单引号只增强可读性, 保持字面量的数值与类型规则.
    constexpr int thousand = 1'000;
    constexpr int hex = 0x1'000;
    static_assert(thousand == 1000, "decimal separator");
    static_assert(hex == 4096, "hex separator");
}

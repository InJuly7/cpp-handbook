/* demo-meta
{
  "id": "advanced.constant_evaluation.digit_separators",
  "learned": true,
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
    // 数字之间的单引号只用于分组, 不影响值和类型. 十进制的 1'000 就是 1000.
    constexpr int thousand = 1'000;
    // 0x1'000 仍按十六进制读作 0x1000, 对应十进制的 16 * 16 * 16.
    // 0x1000 = 2 的 12 次方 = 4 * 1024 = 4096.
    constexpr int hex = 0x1'000;
    static_assert(thousand == 1000, "decimal separator");
    static_assert(hex == 4096, "hex separator");
}

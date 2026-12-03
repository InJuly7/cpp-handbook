/* demo-meta
{
  "id": "basic.02_operators.arithmetic",
  "title": "四则运算与余数",
  "standard": "c++98",
  "section": "02_operators",
  "kind": "language",
  "tags": [
    "operators",
    "arithmetic"
  ],
  "prerequisites": [
    "basic.01_values.fundamental_types"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/operator_arithmetic.html"
  ],
  "knowledge_points": [
    "加减乘除与取余",
    "整数除法和浮点除法",
    "运算优先级与括号"
  ]
}
*/

#include <cassert>

int main() {
    int a = 7;
    int b = 2;
    assert(a + b == 9);
    assert(a - b == 5);
    assert(a * b == 14);
    assert(a / b == 3);
    assert(a % b == 1);
    assert(7.0 / 2.0 == 3.5);
    assert(2 + 3 * 4 == 14);
    assert((2 + 3) * 4 == 20);
}

/* demo-meta
{
  "id": "basic.02_operators.assignment_increment",
  "title": "复合赋值与自增",
  "standard": "c++98",
  "section": "02_operators",
  "kind": "language",
  "tags": [
    "operators",
    "assignment_increment"
  ],
  "prerequisites": [
    "basic.01_values.fundamental_types"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/operator_incdec.html"
  ]
}
*/

#include <cassert>

int main() {
    int value = 2;
    value += 3;
    value *= 2;
    value -= 4;
    value /= 2;
    assert(value == 3);
    int before = value++;
    assert(before == 3 && value == 4);
    int after = ++value;
    assert(after == 5 && value == 5);
    // 每个表达式只修改 value 一次.
}

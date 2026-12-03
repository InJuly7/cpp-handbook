/* demo-meta
{
  "id": "basic.02_operators.boolean_conversions",
  "title": "布尔值与算术类型转换",
  "standard": "c++98",
  "section": "02_operators",
  "kind": "language",
  "tags": [
    "operators",
    "boolean_conversions"
  ],
  "knowledge_points": [
    "零转换为 false",
    "非零整数和浮点数转换为 true",
    "true 与 false 转换为 1 与 0"
  ],
  "prerequisites": [
    "basic.01_values.fundamental_types",
    "basic.02_operators.conversions"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/implicit_conversion.html"
  ]
}
*/

#include <cassert>

int main() {
    bool zero = static_cast<bool>(0);
    bool negative = static_cast<bool>(-3);
    bool fraction = static_cast<bool>(0.5);
    int one = true;
    int none = false;
    assert(!zero && negative && fraction);
    assert(one == 1 && none == 0);
    assert(static_cast<double>(true) == 1.0);
}

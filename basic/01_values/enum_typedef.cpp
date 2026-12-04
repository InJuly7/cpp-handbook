/* demo-meta
{
  "id": "basic.01_values.enum_typedef",
  "learned": true,
  "title": "枚举与类型别名",
  "standard": "c++98",
  "section": "01_values",
  "kind": "language",
  "tags": [
    "values",
    "enum_typedef"
  ],
  "prerequisites": [
    "basic.01_values.fundamental_types",
    "basic.02_operators.conversions"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/enum.html"
  ],
  "knowledge_points": [
    "无作用域枚举",
    "枚举值递增",
    "typedef 类型别名",
    "枚举转整数"
  ]
}
*/

#include <cassert>

// 后续枚举值依次加 1: green 为 2, blue 为 3.
enum Color { red = 1, green, blue };
// Count 是 unsigned int 的别名, 仍然是同一种类型.
typedef unsigned int Count;

int main() {
    Color color = green;
    Count count = 3;
    assert(color == green);
    assert(static_cast<int>(blue) == 3);
    assert(count == 3u);
}

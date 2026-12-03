/* demo-meta
{
  "id": "basic.01_values.enum_typedef",
  "title": "枚举与类型别名",
  "standard": "c++98",
  "section": "01_values",
  "kind": "language",
  "tags": [
    "values",
    "enum_typedef"
  ],
  "prerequisites": [
    "basic.01_values.variables"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/enum.html"
  ]
}
*/

#include <cassert>

enum Color { red = 1, green, blue };
typedef unsigned int Count;

int main() {
    Color color = green;
    Count count = 3;
    assert(color == green);
    assert(static_cast<int>(blue) == 3);
    assert(count == 3u);
}

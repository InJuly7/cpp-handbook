/* demo-meta
{
  "id": "basic.01_values.fundamental_types",
  "title": "整数浮点字符和布尔值",
  "standard": "c++98",
  "section": "01_values",
  "kind": "language",
  "tags": [
    "values",
    "fundamental_types"
  ],
  "prerequisites": [
    "basic.01_values.variables"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/types.html"
  ],
  "knowledge_points": [
    "int 与 unsigned int",
    "double",
    "char 与 bool",
    "sizeof(char)"
  ]
}
*/

#include <cassert>

int main() {
    int whole = 7;
    unsigned int natural = 9u;
    double fraction = 0.5;
    char letter = 'A';
    bool ready = true;
    assert(whole == 7 && natural == 9u);
    assert(fraction * 2.0 == 1.0);
    assert(letter == 'A' && ready);
    assert(sizeof(char) == 1);
}

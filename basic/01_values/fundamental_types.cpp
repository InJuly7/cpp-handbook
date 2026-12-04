/* demo-meta
{
  "id": "basic.01_values.fundamental_types",
  "learned": true,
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
    // int 表示整数, unsigned int 表示非负整数; double 表示浮点数.
    int whole = 7;
    unsigned int natural = 9u;
    double fraction = 0.5;
    // char 保存字符, bool 保存 true 或 false.
    char letter = 'A';
    bool ready = true;
    assert(whole == 7 && natural == 9u);
    assert(fraction * 2.0 == 1.0);
    assert(letter == 'A' && ready);
    // sizeof 的单位是字节; char 的大小由标准规定为 1.
    assert(sizeof(char) == 1);
}

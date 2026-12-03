/* demo-meta
{
  "id": "basic.01_values.literals",
  "title": "字面量与转义字符",
  "standard": "c++98",
  "section": "01_values",
  "kind": "language",
  "tags": [
    "values",
    "literals"
  ],
  "prerequisites": [
    "basic.01_values.fundamental_types"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/escape.html"
  ],
  "knowledge_points": [
    "十进制, 十六进制与八进制",
    "换行转义",
    "字符串终止符"
  ]
}
*/

#include <cassert>

int main() {
    int decimal = 16;
    int hex = 0x10;
    int octal = 020;
    const char text[] = "a\nb";
    assert(decimal == hex && hex == octal);
    assert(text[1] == '\n');
    assert(text[3] == '\0');
}

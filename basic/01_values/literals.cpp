/* demo-meta
{
  "id": "basic.01_values.literals",
  "learned": true,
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
    // 分别用十进制, 十六进制, 八进制整数字面量初始化 decimal, hex 和 octal.
    // 0x 前缀表示十六进制, 0 前缀表示八进制.
    int decimal = 16;
    int hex = 0x10;
    int octal = 020;
    // \n 占一个字符, 字符串末尾自动附加 \0.
    const char text[] = "a\nb";
    assert(decimal == hex && hex == octal);
    assert(text[1] == '\n');
    assert(text[3] == '\0');
}

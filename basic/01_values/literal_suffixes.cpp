/* demo-meta
{
  "id": "basic.01_values.literal_suffixes",
  "learned": true,
  "title": "字面量后缀与重载选择",
  "standard": "c++98",
  "section": "01_values",
  "kind": "language",
  "tags": [
    "values",
    "literal_suffixes"
  ],
  "knowledge_points": [
    "整数的 L 与 u 后缀",
    "浮点数的 f 与 L 后缀",
    "无后缀整数和浮点数的类型",
    "通过函数重载验证类型"
  ],
  "prerequisites": [
    "basic.01_values.literals",
    "basic.04_functions.overloading"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/integer_literal.html",
    "https://en.cppreference.com/w/cpp/language/floating_literal.html"
  ]
}
*/

#include <cassert>

int kind(int) { return 1; }
int kind(long) { return 2; }
int kind(unsigned int) { return 3; }
int kind(float) { return 4; }
int kind(double) { return 5; }
int kind(long double) { return 6; }
int main() {
    // 7, 7L, 7u 分别读作无后缀, 带 L 后缀和带 u 后缀的整数字面量.
    // 这里的小整数无后缀为 int; L 和 u 分别指定 long 和 unsigned int.
    assert(kind(7) == 1);
    assert(kind(7L) == 2);
    assert(kind(7u) == 3);
    // 浮点字面量默认是 double; f 指定 float, L 指定 long double.
    assert(kind(0.5f) == 4);
    assert(kind(0.5) == 5);
    assert(kind(0.5L) == 6);
}

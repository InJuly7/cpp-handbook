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
    // 定义 int 类型的变量 whole, 用 7 初始化它; int 是有符号整数类型.
    int whole = 7;
    // 定义 unsigned int 类型的变量 natural; unsigned int 是无符号整数类型.
    unsigned int natural = 9u;
    // 定义 double 浮点变量 fraction, 用 0.5 初始化它.
    double fraction = 0.5;
    // 定义 char 字符变量 letter, 用字符字面量 'A' 初始化它.
    char letter = 'A';
    // 定义 bool 布尔变量 ready, 用 true 初始化它; bool 表示 true 或 false.
    bool ready = true;
    assert(whole == 7 && natural == 9u);
    assert(fraction * 2.0 == 1.0);
    assert(letter == 'A' && ready);
    // sizeof 的单位是字节; char 的大小由标准规定为 1.
    assert(sizeof(char) == 1);
}

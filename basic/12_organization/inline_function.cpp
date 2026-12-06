/* demo-meta
{
  "id": "basic.12_organization.inline_function",
  "learned": true,
  "title": "inline 函数",
  "standard": "c++98",
  "section": "12_organization",
  "kind": "language",
  "tags": [
    "organization",
    "inline_function"
  ],
  "prerequisites": [
    "basic.04_functions.value_parameters"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/inline.html"
  ],
  "knowledge_points": [
    "inline 函数声明",
    "正常函数调用",
    "内联展开属于编译器决策"
  ]
}
*/

#include <cassert>

// 定义带 inline 说明符的函数 square, 形参和返回类型都是 int.
// inline 允许把函数定义放进头文件,让多个 .cpp 包含.
// 是否内联展开由编译器决定
inline int square(int value) { return value * value; }

int main() {
    assert(square(3) == 9);
    // inline 涉及定义规则, 实际内联由编译器决定.
}

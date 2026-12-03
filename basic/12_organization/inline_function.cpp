/* demo-meta
{
  "id": "basic.12_organization.inline_function",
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
  ]
}
*/

#include <cassert>

inline int square(int value) { return value * value; }

int main() {
    assert(square(3) == 9);
    // inline 涉及定义规则, 实际内联由编译器决定.
}

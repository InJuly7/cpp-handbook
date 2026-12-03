/* demo-meta
{
  "id": "basic.02_operators.conditional",
  "title": "条件运算符",
  "standard": "c++98",
  "section": "02_operators",
  "kind": "language",
  "tags": [
    "operators",
    "conditional"
  ],
  "prerequisites": [
    "basic.02_operators.comparison",
    "basic.04_functions.reference_parameters"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/operator_other.html"
  ],
  "knowledge_points": [
    "条件运算符选择结果",
    "同类型左值分支返回引用"
  ]
}
*/

#include <cassert>

int main() {
    int a = 3;
    int b = 5;
    int smaller = a < b ? a : b;
    assert(smaller == 3);
    int& selected = a < b ? a : b;
    selected = 7;
    assert(a == 7 && b == 5);
}

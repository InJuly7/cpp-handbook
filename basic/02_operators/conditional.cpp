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
    "basic.01_values.fundamental_types"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/operator_other.html"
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

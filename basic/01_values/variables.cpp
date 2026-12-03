/* demo-meta
{
  "id": "basic.01_values.variables",
  "title": "变量初始化与赋值",
  "standard": "c++98",
  "section": "01_values",
  "kind": "language",
  "tags": [
    "values",
    "variables"
  ],
  "prerequisites": [],
  "references": [
    "https://en.cppreference.com/w/cpp/language/initialization.html"
  ]
}
*/

#include <cassert>

int main() {
    int count = 3;
    int price(7);
    int total = count * price;
    assert(total == 21);
    count = 4;
    // total 保存计算时的值.
    assert(total == 21);
    total = count * price;
    assert(total == 28);
}

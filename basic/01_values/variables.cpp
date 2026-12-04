/* demo-meta
{
  "id": "basic.01_values.variables",
  "learned": true,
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
  ],
  "knowledge_points": [
    "复制初始化与直接初始化",
    "变量赋值",
    "计算结果保存为独立值"
  ]
}
*/

#include <cassert>

int main() {
    // 用 = 复制初始化, 用圆括号直接初始化.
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

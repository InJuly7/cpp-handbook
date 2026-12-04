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
    // 定义 int 变量 count, 用 3 复制初始化它.
    int count = 3;
    // 定义 int 变量 price, 用 7 直接初始化它.
    int price(7);
    int total = count * price;
    assert(total == 21);
    // 将 4 赋给已有变量 count.
    count = 4;
    // total 保存计算时的值.
    assert(total == 21);
    total = count * price;
    assert(total == 28);
}

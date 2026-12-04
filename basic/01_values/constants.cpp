/* demo-meta
{
  "id": "basic.01_values.constants",
  "learned": true,
  "title": "常量与常量表达式",
  "standard": "c++98",
  "section": "01_values",
  "kind": "language",
  "tags": [
    "values",
    "constants"
  ],
  "prerequisites": [
    "basic.01_values.fundamental_types"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/cv.html"
  ],
  "knowledge_points": [
    "const 常量",
    "整型常量表达式作为数组长度",
    "浮点常量"
  ]
}
*/

#include <cassert>

int main() {
    // 定义 const int 对象 count, 用 3 初始化它.
    // const 对象初始化后保持值不变; 这里的 count 也可作为数组长度.
    const int count = 3;
    int values[count] = {2, 4, 6};
    assert(values[count - 1] == 6);
    const double scale = 0.5;
    assert(scale * 8.0 == 4.0);
}

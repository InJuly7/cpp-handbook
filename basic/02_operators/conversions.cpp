/* demo-meta
{
  "id": "basic.02_operators.conversions",
  "learned": true,
  "title": "数值转换与 static_cast",
  "standard": "c++98",
  "section": "02_operators",
  "kind": "language",
  "tags": [
    "operators",
    "conversions"
  ],
  "prerequisites": [
    "basic.02_operators.arithmetic"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/static_cast.html"
  ],
  "knowledge_points": [
    "整数隐式转浮点",
    "static_cast 显式转换",
    "浮点转整数截断"
  ]
}
*/

#include <cassert>

int main() {
    int count = 3;
    // 将 count 的 int 值隐式转换为 double, 初始化 promoted.
    double promoted = count;
    // 用 static_cast<double>(count) 将 count 显式转换为 double.
    // 先把一个操作数转成 double, 再执行浮点除法.
    double ratio = static_cast<double>(count) / 2;
    // 范围内的浮点数转整数时舍去小数部分.
    int truncated = static_cast<int>(3.75);
    assert(promoted == 3.0);
    assert(ratio == 1.5);
    assert(truncated == 3);
}

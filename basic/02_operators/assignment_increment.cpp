/* demo-meta
{
  "id": "basic.02_operators.assignment_increment",
  "learned": true,
  "title": "复合赋值与自增",
  "standard": "c++98",
  "section": "02_operators",
  "kind": "language",
  "tags": [
    "operators",
    "assignment_increment"
  ],
  "prerequisites": [
    "basic.02_operators.arithmetic"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/operator_incdec.html"
  ],
  "knowledge_points": [
    "复合赋值",
    "后置自增返回旧值",
    "前置自增返回新值"
  ]
}
*/

#include <cassert>

int main() {
    int value = 2;
    // 对 value 执行加 3 的复合赋值; 下面再分别执行乘, 减, 除的复合赋值.
    value += 3;
    value *= 2;
    value -= 4;
    value /= 2;
    assert(value == 3);
    // 对 value 作后置自增, 用该表达式初始化 before.
    // 后置 ++ 先产生旧值, 再递增变量.
    int before = value++;
    assert(before == 3 && value == 4);
    // 对 value 作前置自增, 用该表达式初始化 after.
    // 前置 ++ 先递增变量, 表达式使用新值.
    int after = ++value;
    assert(after == 5 && value == 5);
    // 每个表达式只修改 value 一次.
}

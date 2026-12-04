/* demo-meta
{
  "id": "basic.04_functions.value_parameters",
  "learned": true,
  "title": "按值传参和返回值",
  "standard": "c++98",
  "section": "04_functions",
  "kind": "language",
  "tags": [
    "functions",
    "value_parameters"
  ],
  "prerequisites": [
    "basic.02_operators.arithmetic"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/functions.html"
  ],
  "knowledge_points": [
    "函数定义与调用",
    "形参的按值复制",
    "返回计算结果"
  ]
}
*/

#include <cassert>

// 形参 a 按值接收 value 的副本, 修改 a 保留原实参的值.
// 形参 b 按值接收实参表达式 4 的值.
// 定义函数 add, 两个 int 值形参分别为 a 和 b, 返回类型为 int.
int add(int a, int b) {
    a += b;
    return a;
}

int main() {
    int value = 3;
    int result = add(value, 4);
    assert(value == 3 && result == 7);
}

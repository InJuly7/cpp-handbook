/* demo-meta
{
  "id": "basic.04_functions.value_parameters",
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

int add(int a, int b) {
    a += b;
    return a;
}

int main() {
    int value = 3;
    int result = add(value, 4);
    assert(value == 3 && result == 7);
}

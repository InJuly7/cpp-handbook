/* demo-meta
{
  "id": "basic.04_functions.recursion",
  "learned": true,
  "title": "递归与终止条件",
  "standard": "c++98",
  "section": "04_functions",
  "kind": "language",
  "tags": [
    "functions",
    "recursion"
  ],
  "prerequisites": [
    "basic.04_functions.value_parameters",
    "basic.03_control_flow.if_else"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/functions.html"
  ],
  "knowledge_points": [
    "函数递归调用",
    "递归终止条件",
    "阶乘的边界输入"
  ]
}
*/

#include <cassert>

unsigned int factorial(unsigned int n) {
    // factorial 的函数体再次调用 factorial, 称为递归调用.
    // 递归先处理终止条件, 否则继续计算规模更小的 factorial(n - 1).
    if (n < 2) {
        return 1;
    }
    return n * factorial(n - 1);
}

int main() {
    assert(factorial(0) == 1);
    assert(factorial(5) == 120);
}

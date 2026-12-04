/* demo-meta
{
  "id": "basic.02_operators.short_circuit",
  "learned": true,
  "title": "逻辑短路求值",
  "standard": "c++98",
  "section": "02_operators",
  "kind": "language",
  "tags": [
    "operators",
    "short_circuit"
  ],
  "prerequisites": [
    "basic.02_operators.comparison",
    "basic.02_operators.assignment_increment"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/operator_logical.html"
  ],
  "knowledge_points": [
    "逻辑与和逻辑或的短路",
    "先检查除数",
    "被跳过的副作用"
  ]
}
*/

#include <cassert>

int main() {
    int divisor = 0;
    // 用逻辑与表达式初始化 safe, 左右操作数分别为两个比较表达式.
    // && 左边为 false 时跳过右边, 因而这里跳过了除法.
    bool safe = divisor != 0 && 8 / divisor == 2;
    assert(!safe);
    int calls = 0;
    // || 左边为 true 时跳过右边; 左边为 false 才执行右边.
    bool result = true || (++calls > 0);
    assert(result && calls == 0);
    result = false || (++calls > 0);
    assert(result && calls == 1);
}

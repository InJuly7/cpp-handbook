/* demo-meta
{
  "id": "basic.03_control_flow.while_loop",
  "learned": true,
  "title": "while 循环条件",
  "standard": "c++98",
  "section": "03_control_flow",
  "kind": "language",
  "tags": [
    "control_flow",
    "while_loop"
  ],
  "prerequisites": [
    "basic.02_operators.comparison",
    "basic.02_operators.assignment_increment"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/while.html"
  ],
  "knowledge_points": [
    "循环前判断条件",
    "循环状态更新",
    "终止条件"
  ]
}
*/

#include <cassert>

int main() {
    int value = 16;
    int steps = 0;
    // while 循环的条件是 value > 1, 花括号中的语句构成循环体.
    // 每次进入循环体前检查条件; 更新 value 让条件最终变为 false.
    while (value > 1) {
        value /= 2;
        ++steps;
    }
    assert(value == 1 && steps == 4);
}

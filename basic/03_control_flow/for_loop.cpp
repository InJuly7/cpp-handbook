/* demo-meta
{
  "id": "basic.03_control_flow.for_loop",
  "learned": true,
  "title": "for 循环累计",
  "standard": "c++98",
  "section": "03_control_flow",
  "kind": "language",
  "tags": [
    "control_flow",
    "for_loop"
  ],
  "prerequisites": [
    "basic.02_operators.comparison",
    "basic.02_operators.assignment_increment"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/for.html"
  ],
  "knowledge_points": [
    "初始化, 条件与递增",
    "循环累计",
    "嵌套循环"
  ]
}
*/

#include <cassert>

int main() {
    int sum = 0;
    // for 语句的初始化是 int i = 1, 条件是 i <= 5, 迭代表达式是 ++i.
    // 初始化一次; 每轮先检查 i <= 5, 执行循环体后再 ++i.
    for (int i = 1; i <= 5; ++i) {
        sum += i;
    }
    assert(sum == 15);
    int pairs = 0;
    // 每轮外层循环都完整执行内层循环, 共 2 * 3 次.
    for (int row = 0; row < 2; ++row) {
        for (int col = 0; col < 3; ++col) {
            ++pairs;
        }
    }
    assert(pairs == 6);
}

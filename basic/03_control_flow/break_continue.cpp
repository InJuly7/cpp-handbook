/* demo-meta
{
  "id": "basic.03_control_flow.break_continue",
  "learned": false,
  "title": "跳过与终止循环",
  "standard": "c++98",
  "section": "03_control_flow",
  "kind": "language",
  "tags": [
    "control_flow",
    "break_continue"
  ],
  "prerequisites": [
    "basic.03_control_flow.if_else",
    "basic.03_control_flow.for_loop"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/break.html"
  ],
  "knowledge_points": [
    "break 终止循环",
    "continue 跳过当前轮",
    "筛选后累计"
  ]
}
*/

#include <cassert>

int main() {
    int sum = 0;
    for (int i = 0; i < 10; ++i) {
        if (i == 6) {
            // break 结束当前循环.
            break;
        }
        if (i % 2 == 0) {
            // continue 跳过本轮剩余语句, 接着执行循环的 ++i.
            continue;
        }
        sum += i;
    }
    assert(sum == 1 + 3 + 5);
}

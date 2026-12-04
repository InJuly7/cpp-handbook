/* demo-meta
{
  "id": "basic.03_control_flow.if_else",
  "learned": false,
  "title": "if 与 else 分支",
  "standard": "c++98",
  "section": "03_control_flow",
  "kind": "language",
  "tags": [
    "control_flow",
    "if_else"
  ],
  "prerequisites": [
    "basic.02_operators.comparison"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/if.html"
  ],
  "knowledge_points": [
    "if 与 else if",
    "else 分支",
    "按条件赋值"
  ]
}
*/

#include <cassert>

int main() {
    int score = 75;
    int grade = 0;
    // 依次判断分支条件, 只执行第一个成立的分支; else 处理剩余情况.
    if (score >= 90) {
        grade = 3;
    } else if (score >= 60) {
        grade = 2;
    } else {
        grade = 1;
    }
    assert(grade == 2);
}

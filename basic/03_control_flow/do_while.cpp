/* demo-meta
{
  "id": "basic.03_control_flow.do_while",
  "learned": true,
  "title": "do while 至少执行一次",
  "standard": "c++98",
  "section": "03_control_flow",
  "kind": "language",
  "tags": [
    "control_flow",
    "do_while"
  ],
  "prerequisites": [
    "basic.03_control_flow.while_loop"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/do.html"
  ],
  "knowledge_points": [
    "先执行循环体再判断",
    "条件为假时仍执行一次"
  ]
}
*/

#include <cassert>

int main() {
    int visits = 0;
    // do 后是循环体, while 后的 false 是循环条件.
    // do-while 先执行循环体, 所以初始条件为 false 也会执行一次.
    do {
        ++visits;
    } while (false);
    assert(visits == 1);
}

/* demo-meta
{
  "id": "basic.03_control_flow.break_continue",
  "title": "跳过与终止循环",
  "standard": "c++98",
  "section": "03_control_flow",
  "kind": "language",
  "tags": [
    "control_flow",
    "break_continue"
  ],
  "prerequisites": [
    "basic.02_operators.comparison"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/break.html"
  ]
}
*/

#include <cassert>

int main() {
    int sum = 0;
    for (int i = 0; i < 10; ++i) {
        if (i == 6) {
            break;
        }
        if (i % 2 == 0) {
            continue;
        }
        sum += i;
    }
    assert(sum == 1 + 3 + 5);
}

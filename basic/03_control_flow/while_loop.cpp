/* demo-meta
{
  "id": "basic.03_control_flow.while_loop",
  "title": "while 循环条件",
  "standard": "c++98",
  "section": "03_control_flow",
  "kind": "language",
  "tags": [
    "control_flow",
    "while_loop"
  ],
  "prerequisites": [
    "basic.02_operators.comparison"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/while.html"
  ]
}
*/

#include <cassert>

int main() {
    int value = 16;
    int steps = 0;
    while (value > 1) {
        value /= 2;
        ++steps;
    }
    assert(value == 1 && steps == 4);
}

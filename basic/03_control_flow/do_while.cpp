/* demo-meta
{
  "id": "basic.03_control_flow.do_while",
  "title": "do while 至少执行一次",
  "standard": "c++98",
  "section": "03_control_flow",
  "kind": "language",
  "tags": [
    "control_flow",
    "do_while"
  ],
  "prerequisites": [
    "basic.02_operators.comparison"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/do.html"
  ]
}
*/

#include <cassert>

int main() {
    int visits = 0;
    do {
        ++visits;
    } while (false);
    assert(visits == 1);
}

/* demo-meta
{
  "id": "basic.03_control_flow.for_loop",
  "title": "for 循环累计",
  "standard": "c++98",
  "section": "03_control_flow",
  "kind": "language",
  "tags": [
    "control_flow",
    "for_loop"
  ],
  "prerequisites": [
    "basic.02_operators.comparison"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/for.html"
  ]
}
*/

#include <cassert>

int main() {
    int sum = 0;
    for (int i = 1; i <= 5; ++i) {
        sum += i;
    }
    assert(sum == 15);
    int pairs = 0;
    for (int row = 0; row < 2; ++row) {
        for (int col = 0; col < 3; ++col) {
            ++pairs;
        }
    }
    assert(pairs == 6);
}

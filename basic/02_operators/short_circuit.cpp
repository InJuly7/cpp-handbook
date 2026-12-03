/* demo-meta
{
  "id": "basic.02_operators.short_circuit",
  "title": "逻辑短路求值",
  "standard": "c++98",
  "section": "02_operators",
  "kind": "language",
  "tags": [
    "operators",
    "short_circuit"
  ],
  "prerequisites": [
    "basic.01_values.fundamental_types"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/operator_logical.html"
  ]
}
*/

#include <cassert>

int main() {
    int divisor = 0;
    bool safe = divisor != 0 && 8 / divisor == 2;
    assert(!safe);
    int calls = 0;
    bool result = true || (++calls > 0);
    assert(result && calls == 0);
    result = false || (++calls > 0);
    assert(result && calls == 1);
}

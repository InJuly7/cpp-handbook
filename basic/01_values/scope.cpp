/* demo-meta
{
  "id": "basic.01_values.scope",
  "title": "块作用域与遮蔽",
  "standard": "c++98",
  "section": "01_values",
  "kind": "language",
  "tags": [
    "values",
    "scope"
  ],
  "prerequisites": [
    "basic.01_values.variables"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/scope.html"
  ]
}
*/

#include <cassert>

int main() {
    int value = 3;
    {
        int value = 8;
        assert(value == 8);
    }
    assert(value == 3);
}

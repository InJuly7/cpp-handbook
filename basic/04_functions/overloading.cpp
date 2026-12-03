/* demo-meta
{
  "id": "basic.04_functions.overloading",
  "title": "函数重载",
  "standard": "c++98",
  "section": "04_functions",
  "kind": "language",
  "tags": [
    "functions",
    "overloading"
  ],
  "prerequisites": [
    "basic.01_values.variables"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/overload_resolution.html"
  ]
}
*/

#include <cassert>

int twice(int value) { return value * 2; }
double twice(double value) { return value * 2.0; }

int main() {
    assert(twice(3) == 6);
    assert(twice(1.25) == 2.5);
}

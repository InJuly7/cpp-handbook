/* demo-meta
{
  "id": "basic.04_functions.value_parameters",
  "title": "按值传参和返回值",
  "standard": "c++98",
  "section": "04_functions",
  "kind": "language",
  "tags": [
    "functions",
    "value_parameters"
  ],
  "prerequisites": [
    "basic.01_values.variables"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/functions.html"
  ]
}
*/

#include <cassert>

int add(int a, int b) {
    a += b;
    return a;
}

int main() {
    int value = 3;
    int result = add(value, 4);
    assert(value == 3 && result == 7);
}

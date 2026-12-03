/* demo-meta
{
  "id": "basic.04_functions.function_pointer",
  "title": "函数指针与回调",
  "standard": "c++98",
  "section": "04_functions",
  "kind": "language",
  "tags": [
    "functions",
    "function_pointer"
  ],
  "prerequisites": [
    "basic.01_values.variables"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/pointer.html"
  ]
}
*/

#include <cassert>

int square(int value) { return value * value; }
int apply(int value, int (*operation)(int)) {
    return operation(value);
}

int main() {
    int (*operation)(int) = &square;
    assert(operation(4) == 16);
    assert(apply(3, square) == 9);
}

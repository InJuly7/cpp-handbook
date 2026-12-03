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
    "basic.04_functions.value_parameters",
    "basic.06_pointers.address_dereference"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/pointer.html"
  ],
  "knowledge_points": [
    "函数指针声明",
    "函数地址",
    "通过函数指针调用",
    "回调参数"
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

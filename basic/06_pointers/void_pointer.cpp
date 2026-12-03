/* demo-meta
{
  "id": "basic.06_pointers.void_pointer",
  "title": "void 指针恢复原类型",
  "standard": "c++98",
  "section": "06_pointers",
  "kind": "language",
  "tags": [
    "pointers",
    "void_pointer"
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

int main() {
    int value = 6;
    void* erased = &value;
    int* restored = static_cast<int*>(erased);
    *restored = 9;
    assert(value == 9);
}

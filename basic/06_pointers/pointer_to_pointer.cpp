/* demo-meta
{
  "id": "basic.06_pointers.pointer_to_pointer",
  "title": "二级指针修改指向",
  "standard": "c++98",
  "section": "06_pointers",
  "kind": "language",
  "tags": [
    "pointers",
    "pointer_to_pointer"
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

void point_to(int** output, int* target) {
    *output = target;
}

int main() {
    int value = 7;
    int* pointer = 0;
    point_to(&pointer, &value);
    assert(*pointer == 7);
}

/* demo-meta
{
  "id": "basic.06_pointers.pointer_to_pointer",
  "learned": false,
  "title": "二级指针修改指向",
  "standard": "c++98",
  "section": "06_pointers",
  "kind": "language",
  "tags": [
    "pointers",
    "pointer_to_pointer"
  ],
  "prerequisites": [
    "basic.06_pointers.address_dereference",
    "basic.04_functions.value_parameters"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/pointer.html"
  ],
  "knowledge_points": [
    "二级指针",
    "通过指针参数修改调用方指针"
  ]
}
*/

#include <cassert>

// 形参 output 是指向 int 指针的指针, 也称二级指针; target 是指向 int 的指针.
void point_to(int** output, int* target) {
    // output 指向调用方的指针变量, 解引用一次即可修改那个指针.
    *output = target;
}

int main() {
    int value = 7;
    int* pointer = 0;
    point_to(&pointer, &value);
    assert(*pointer == 7);
}

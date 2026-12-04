/* demo-meta
{
  "id": "basic.06_pointers.pointer_reference",
  "learned": false,
  "title": "指针的引用",
  "standard": "c++98",
  "section": "06_pointers",
  "kind": "language",
  "tags": [
    "pointers",
    "pointer_reference"
  ],
  "knowledge_points": [
    "int*& 绑定指针变量",
    "通过引用参数改变调用方指向",
    "通过新指向修改目标对象"
  ],
  "prerequisites": [
    "basic.06_pointers.address_dereference",
    "basic.04_functions.reference_parameters"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/reference.html"
  ]
}
*/

#include <cassert>

// int*& 绑定调用方的指针变量, 给 slot 赋值会改变调用方的指向.
void point_at(int*& slot, int& target) { slot = &target; }
int main() {
    int first = 3;
    int second = 5;
    int* pointer = &first;
    point_at(pointer, second);
    *pointer = 7;
    assert(first == 3 && second == 7);
}

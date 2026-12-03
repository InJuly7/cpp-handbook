/* demo-meta
{
  "id": "basic.06_pointers.address_dereference",
  "title": "取地址与解引用",
  "standard": "c++98",
  "section": "06_pointers",
  "kind": "language",
  "tags": [
    "pointers",
    "address_dereference"
  ],
  "prerequisites": [
    "basic.01_values.variables"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/pointer.html"
  ],
  "knowledge_points": [
    "取地址与解引用",
    "通过指针修改对象",
    "零指针初始化"
  ]
}
*/

#include <cassert>

int main() {
    int value = 3;
    int* pointer = &value;
    assert(*pointer == 3);
    *pointer = 8;
    assert(value == 8);
    int* empty = 0;
    assert(empty == 0);
}

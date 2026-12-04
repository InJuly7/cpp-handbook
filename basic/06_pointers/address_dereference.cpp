/* demo-meta
{
  "id": "basic.06_pointers.address_dereference",
  "learned": true,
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
    // 定义指向 int 的指针 pointer, 用 value 的地址初始化它.
    // &value 取得地址, *pointer 访问该地址指向的对象.
    int* pointer = &value;
    assert(*pointer == 3);
    *pointer = 8;
    assert(value == 8);
    // 这里的整数常量 0 用来初始化空指针.
    int* empty = 0;
    assert(empty == 0);
}

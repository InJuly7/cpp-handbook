/* demo-meta
{
  "id": "basic.06_pointers.pointer_const",
  "learned": false,
  "title": "指针与 const",
  "standard": "c++98",
  "section": "06_pointers",
  "kind": "language",
  "tags": [
    "pointers",
    "pointer_const"
  ],
  "prerequisites": [
    "basic.06_pointers.address_dereference",
    "basic.01_values.constants"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/pointer.html"
  ],
  "knowledge_points": [
    "指向常量的指针",
    "指针本身为 const",
    "两者同时为 const"
  ]
}
*/

#include <cassert>

int main() {
    int first = 3;
    int second = 5;
    // 定义指向 const int 的指针 view, 用 first 的地址初始化它.
    // const 修饰 int: 不能通过 view 修改所指对象, 指针本身可改指向.
    const int* view = &first;
    view = &second;
    assert(*view == 5);
    // 定义指向 int 的 const 指针 fixed, 用 first 的地址初始化它.
    // const 修饰指针: 指向固定, 仍可通过它修改数据.
    int* const fixed = &first;
    *fixed = 7;
    assert(first == 7);
    // 定义指向 const int 的 const 指针 frozen, 用 second 的地址初始化它.
    // 两处 const 分别约束数据和指针.
    const int* const frozen = &second;
    assert(*frozen == 5);
}

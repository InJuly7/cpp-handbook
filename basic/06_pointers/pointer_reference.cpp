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

// 形参 slot 是指向 int 的指针的左值引用, 调用时绑定到实参指针对象.
// 形参 target 是 int 类型的左值引用, 调用时绑定到实参 int 对象.
// 给 slot 赋值会修改调用方的指针, 使它指向 target 所绑定的对象.
void point_at(int*& slot, int& target) { slot = &target; }
int main() {
    int first = 3;
    int second = 5;
    // pointer 本身也是对象: 它是一个指向 int 的指针, 初始指向 first.
    int* pointer = &first;
    // slot 绑定到指针对象 pointer, target 绑定到 int 对象 second.
    point_at(pointer, second);
    // pointer 已改为指向 second; 解引用后赋值修改的是 second.
    *pointer = 7;
    assert(first == 3 && second == 7);
}

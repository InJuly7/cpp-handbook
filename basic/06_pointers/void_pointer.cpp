/* demo-meta
{
  "id": "basic.06_pointers.void_pointer",
  "learned": false,
  "title": "void 指针恢复原类型",
  "standard": "c++98",
  "section": "06_pointers",
  "kind": "language",
  "tags": [
    "pointers",
    "void_pointer"
  ],
  "prerequisites": [
    "basic.06_pointers.address_dereference",
    "basic.02_operators.conversions"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/pointer.html"
  ],
  "knowledge_points": [
    "对象指针转 void*",
    "static_cast 恢复原类型",
    "经恢复后的指针写入"
  ]
}
*/

#include <cassert>

int main() {
    int value = 6;
    // 定义 void 指针 erased, 用 int 对象 value 的地址初始化它.
    void* erased = &value;
    // void* 暂时隐藏对象类型; 恢复为原来的 int* 后再访问对象.
    int* restored = static_cast<int*>(erased);
    *restored = 9;
    assert(value == 9);
}

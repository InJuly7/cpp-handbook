/* demo-meta
{
  "id": "basic.08_lifetime.new_delete",
  "learned": true,
  "title": "动态对象与释放",
  "standard": "c++98",
  "section": "08_lifetime",
  "kind": "language",
  "tags": [
    "lifetime",
    "new_delete"
  ],
  "prerequisites": [
    "basic.06_pointers.address_dereference"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/new.html"
  ],
  "knowledge_points": [
    "new 分配并初始化单个对象",
    "解引用访问",
    "delete 释放",
    "指针置零"
  ]
}
*/

#include <cassert>

int main() {
    // 用 new int(7) 创建并直接初始化一个动态 int 对象, 用所得指针初始化 value.
    // new 分配并初始化对象; 对应的 delete 结束对象生存期并释放存储.
    int* value = new int(7);
    assert(*value == 7);
    *value = 9;
    assert(*value == 9);
    // 释放指针指向的对象所占的存储空间
    delete value;
    // delete 后把这个指针置零, 后续仅检查空指针状态.
    value = 0;
    assert(value == 0);
}

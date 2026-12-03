/* demo-meta
{
  "id": "basic.08_lifetime.new_delete",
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
    int* value = new int(7);
    assert(*value == 7);
    *value = 9;
    assert(*value == 9);
    delete value;
    value = 0;
    assert(value == 0);
}

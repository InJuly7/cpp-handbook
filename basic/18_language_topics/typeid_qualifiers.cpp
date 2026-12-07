/* demo-meta
{
  "id": "basic.18_language_topics.typeid_qualifiers",
  "learned": true,
  "title": "typeid 的引用与限定符规则",
  "standard": "c++98",
  "section": "18_language_topics",
  "kind": "language",
  "tags": [
    "18_language_topics",
    "typeid_qualifiers"
  ],
  "knowledge_points": [
    "typeid 忽略引用和顶层 cv",
    "指向 const 对象的指针保留底层限定",
    "使用 type_info 比较类型身份"
  ],
  "prerequisites": [
    "basic.06_pointers.pointer_const"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/typeid.html"
  ]
}
*/

#include <cassert>
#include <typeinfo>

int main() {
    int value = 3;
    const int& alias = value;
    int* const p = &value;
    // typeid 的类型身份忽略引用及顶层 const/volatile.
    assert(typeid(alias) == typeid(int));
    assert(typeid(const volatile int&) == typeid(int));
    assert(typeid(const int) == typeid(int));
    assert(typeid(const volatile int) == typeid(int));
    assert(typeid(int*) == typeid(p));
    // 但保留指针所指类型的限定, 保留底层const
    const int* pointer = &value;
    assert(typeid(pointer) == typeid(const int*));
    assert(typeid(pointer) != typeid(int*));
    // type_info::name() 的文本由实现决定, 类型身份通过 == 比较.
}

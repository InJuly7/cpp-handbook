/* demo-meta
{
  "id": "basic.18_language_topics.const_cast",
  "title": "恢复原本可变对象的可写视图",
  "standard": "c++98",
  "section": "18_language_topics",
  "kind": "language",
  "tags": [
    "language_topics",
    "const_cast"
  ],
  "prerequisites": [
    "basic.07_classes.struct"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/const_cast.html"
  ]
}
*/

#include <cassert>

int main() {
    int value = 3;
    const int* view = &value;
    int* writable = const_cast<int*>(view);
    *writable = 5;
    assert(value == 5);
    // 对象本身为 const 时, 去掉 const 后写入是未定义行为.
}

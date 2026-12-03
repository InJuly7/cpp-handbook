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
    "basic.07_classes.constructor"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/new.html"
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

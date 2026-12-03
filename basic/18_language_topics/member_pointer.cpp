/* demo-meta
{
  "id": "basic.18_language_topics.member_pointer",
  "title": "成员指针",
  "standard": "c++98",
  "section": "18_language_topics",
  "kind": "language",
  "tags": [
    "language_topics",
    "member_pointer"
  ],
  "prerequisites": [
    "basic.07_classes.struct"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/pointer.html"
  ]
}
*/

#include <cassert>

struct Value {
    int data;
    int doubled() const { return data * 2; }
};

int main() {
    Value value = {3};
    int Value::*member = &Value::data;
    int (Value::*method)() const = &Value::doubled;
    value.*member = 5;
    assert(value.data == 5);
    assert((value.*method)() == 10);
}

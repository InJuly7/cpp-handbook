/* demo-meta
{
  "id": "basic.07_classes.friend",
  "learned": false,
  "title": "友元函数访问私有成员",
  "standard": "c++98",
  "section": "07_classes",
  "kind": "language",
  "tags": [
    "classes",
    "friend"
  ],
  "prerequisites": [
    "basic.07_classes.encapsulation",
    "basic.04_functions.value_parameters"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/friend.html"
  ],
  "knowledge_points": [
    "友元函数声明",
    "非成员函数访问私有数据"
  ]
}
*/

#include <cassert>

class Box {
    int value_;

   public:
    explicit Box(int value) : value_(value) {}
    // friend 授予这个非成员函数访问 Box 私有成员的权限.
    friend int read(const Box& box);
};
int read(const Box& box) { return box.value_; }

int main() {
    Box box(8);
    assert(read(box) == 8);
}

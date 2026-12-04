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
    // 声明非成员函数 read, 并将它声明为 Box 的友元.
    // friend 授予这个非成员函数访问 Box 私有成员的权限.
    friend int read(const Box& box);
};
// 形参 box 是 const Box 类型的左值引用, 绑定到实参类对象.
int read(const Box& box) { return box.value_; }

int main() {
    Box box(8);
    // 形参 box 绑定到这里的 Box 对象 box, 不复制对象.
    assert(read(box) == 8);
}

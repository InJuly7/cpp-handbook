/* demo-meta
{
  "id": "basic.07_classes.constructor",
  "learned": true,
  "title": "构造函数与初始化列表",
  "standard": "c++98",
  "section": "07_classes",
  "kind": "language",
  "tags": [
    "classes",
    "constructor"
  ],
  "prerequisites": [
    "basic.07_classes.encapsulation"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/initializer_list.html"
  ],
  "knowledge_points": [
    "带参数构造函数",
    "成员初始化列表",
    "构造实参决定对象状态"
  ]
}
*/

#include <cassert>

class Rectangle {
    int width_;
    int height_;

   public:
    // 定义 Rectangle 构造函数, 两个 int 形参为 width 和 height.
    // 冒号后的成员初始化列表直接用构造实参初始化成员.
    // 构造实参:调用构造函数时传入的实参
    Rectangle(int width, int height) : width_(width), height_(height) {}
    int area() const { return width_ * height_; }
};

int main() {
    // 定义 Rectangle 对象 rectangle, 用实参 3 和 4 直接初始化它, 调用构造函数.
    Rectangle rectangle(3, 4);
    assert(rectangle.area() == 12);
}

/* demo-meta
{
  "id": "basic.07_classes.constructor",
  "title": "构造函数与初始化列表",
  "standard": "c++98",
  "section": "07_classes",
  "kind": "language",
  "tags": [
    "classes",
    "constructor"
  ],
  "prerequisites": [
    "basic.04_functions.value_parameters"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/initializer_list.html"
  ]
}
*/

#include <cassert>

class Rectangle {
    int width_;
    int height_;
public:
    Rectangle(int width, int height) : width_(width), height_(height) {}
    int area() const { return width_ * height_; }
};

int main() {
    Rectangle rectangle(3, 4);
    assert(rectangle.area() == 12);
}

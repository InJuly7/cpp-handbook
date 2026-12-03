/* demo-meta
{
  "id": "basic.09_inheritance.abstract_class",
  "title": "纯虚函数与抽象接口",
  "standard": "c++98",
  "section": "09_inheritance",
  "kind": "language",
  "tags": [
    "inheritance",
    "abstract_class"
  ],
  "prerequisites": [
    "basic.07_classes.constructor"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/abstract_class.html"
  ]
}
*/

#include <cassert>

class Shape {
public:
    virtual ~Shape() {}
    virtual int area() const = 0;
};
class Square : public Shape {
    int side_;
public:
    explicit Square(int side) : side_(side) {}
    virtual int area() const { return side_ * side_; }
};

int main() {
    Square square(3);
    const Shape& shape = square;
    assert(shape.area() == 9);
}

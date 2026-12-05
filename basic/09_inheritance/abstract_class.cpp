/* demo-meta
{
  "id": "basic.09_inheritance.abstract_class",
  "learned": true,
  "title": "纯虚函数与抽象接口",
  "standard": "c++98",
  "section": "09_inheritance",
  "kind": "language",
  "tags": [
    "inheritance",
    "abstract_class"
  ],
  "prerequisites": [
    "basic.09_inheritance.virtual_function"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/abstract_class.html"
  ],
  "knowledge_points": [
    "纯虚函数",
    "抽象基类接口",
    "派生类实现",
    "通过接口调用"
  ]
}
*/

#include <cassert>

class Shape {
   public:
    virtual ~Shape() {}
    // 声明 const 纯虚成员函数 area, 返回类型为 int, 纯说明符为 = 0.
    // = 0 声明纯虚函数, Shape 成为抽象类, Square 提供具体实现.
    // 抽象类: 至少有一个纯虚函数尚未得到具体实现的类. 纯虚函数可以自己声明, 也可以从基类继承.
    // 抽象类是不能直接创建对象, 用来给派生类规定接口的类;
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

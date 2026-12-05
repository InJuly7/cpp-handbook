/* demo-meta
{
  "id": "basic.09_inheritance.virtual_function",
  "learned": true,
  "title": "虚函数动态分派",
  "standard": "c++98",
  "section": "09_inheritance",
  "kind": "language",
  "tags": [
    "inheritance",
    "virtual_function"
  ],
  "prerequisites": [
    "basic.09_inheritance.base_class"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/virtual.html"
  ],
  "knowledge_points": [
    "virtual 成员函数",
    "派生类重写",
    "通过基类引用动态分派"
  ]
}
*/

#include <cassert>

class Base {
   public:
    virtual ~Base() {}
    // 定义 const 虚成员函数 value, 返回类型为 int.
    virtual int value() const { return 1; }
};
class Derived : public Base {
   public:
    // 定义 Derived::value, 重写基类同签名的虚函数.
    virtual int value() const { return 2; }
};

int main() {
    Derived object;
    const Base& base = object;
    // 派生类没有重写该虚函数时, 会使用继承来的实现
    // 普通虚函数调用会根据实际对象的类型选择实现
    // 通过基类引用调用虚函数, 实际选择 Derived 对应的实现.
    assert(base.value() == 2);
}

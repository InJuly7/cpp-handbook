/* demo-meta
{
  "id": "basic.09_inheritance.slicing",
  "learned": true,
  "title": "按值复制基类产生切片",
  "standard": "c++98",
  "section": "09_inheritance",
  "kind": "language",
  "tags": [
    "inheritance",
    "slicing"
  ],
  "prerequisites": [
    "basic.09_inheritance.virtual_function",
    "basic.08_lifetime.copy_constructor"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/derived_class.html"
  ],
  "knowledge_points": [
    "按值复制基类部分",
    "基类值对象的虚调用",
    "基类引用保留动态类型"
  ]
}
*/

#include <cassert>

struct Base {
    virtual ~Base() {}
    virtual int value() const { return 1; }
};
struct Derived : Base {
    virtual int value() const { return 2; }
};

int main() {
    Derived child;
    // 定义 Base 对象 copy, 用 Derived 对象 child 对它进行复制初始化.
    // 按值构造 Base 只复制基类部分, 得到独立的 Base 对象.
    // 按值复制基类部分:copy 只复制 child 中的 Base 部分,得到一个独立的 Base 对象.即 切片
    Base copy = child;
    // 基类引用继续指向原 Derived 对象, 保留其动态类型.
    const Base& reference = child;
    assert(copy.value() == 1);
    assert(reference.value() == 2);
}

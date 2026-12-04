/* demo-meta
{
  "id": "basic.09_inheritance.dynamic_cast",
  "learned": false,
  "title": "运行时安全向下转换",
  "standard": "c++98",
  "section": "09_inheritance",
  "kind": "language",
  "tags": [
    "inheritance",
    "dynamic_cast"
  ],
  "prerequisites": [
    "basic.09_inheritance.virtual_function",
    "basic.06_pointers.address_dereference"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/dynamic_cast.html"
  ],
  "knowledge_points": [
    "多态基类",
    "dynamic_cast 安全向下转换",
    "成功指针与失败零指针"
  ]
}
*/

#include <cassert>

struct Base {
    virtual ~Base() {}
};
struct Derived : Base {
    int value() const { return 7; }
};

int main() {
    Derived child;
    Base parent;
    Base* base = &child;
    // 用 dynamic_cast<Derived*>(base) 将基类指针向下转换为 Derived 指针, 初始化 success.
    // 对多态对象做运行时类型检查, 成功得到派生指针, 失败得到空指针.
    Derived* success = dynamic_cast<Derived*>(base);
    Base* other = &parent;
    Derived* failure = dynamic_cast<Derived*>(other);
    assert(success != 0 && success->value() == 7);
    assert(failure == 0);
}

/* demo-meta
{
  "id": "basic.09_inheritance.pure_virtual_override",
  "learned": true,
  "title": "将已有虚函数重新声明为纯虚函数",
  "standard": "c++98",
  "section": "09_inheritance",
  "kind": "language",
  "tags": [
    "inheritance",
    "pure_virtual_override"
  ],
  "knowledge_points": [
    "派生类可把已有实现的虚函数重新声明为纯虚函数",
    "最终覆盖函数为纯虚函数时, 类仍是抽象类",
    "后续派生类提供具体实现后才能实例化",
    "限定调用仍可复用最初基类的实现"
  ],
  "prerequisites": [
    "basic.09_inheritance.abstract_class"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/abstract_class.html"
  ]
}
*/

#include <cassert>

struct Base {
    virtual ~Base() {}
    virtual int value() const { return 1; }
};

struct Middle : Base {
    // 声明 Middle::value 为 const 纯虚成员函数, 重写 Base::value.
    // Base 已有实现也不改变 = 0 的要求: Middle 是抽象类.
    virtual int value() const = 0;
};

struct StillAbstract : Middle {};

struct Leaf : Middle {
    virtual int value() const {
        // 用限定名 Base::value() 调用基类实现, 不进行虚分派.
        return Base::value() + 1;
    }
};

int main() {
    /*
     * 错误用法, 不执行:
     * Middle 的最终覆盖函数 value 仍是纯虚函数, 不能创建 Middle 对象.
     * GCC 14 诊断示例:
     * cannot declare variable 'abstract_object' to be of abstract type 'Middle'
     * Middle abstract_object;
     */
    /*
     * 错误用法, 不执行:
     * StillAbstract 继承后未提供 value 的具体实现, 仍是抽象类.
     * GCC 14 诊断示例:
     * cannot declare variable 'abstract_object' to be of abstract type 'StillAbstract'
     * StillAbstract abstract_object;
     */
    Leaf object;
    const Middle& view = object;
    assert(view.value() == 2);
    assert(object.Base::value() == 1);
}

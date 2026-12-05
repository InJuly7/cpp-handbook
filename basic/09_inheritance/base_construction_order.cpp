/* demo-meta
{
  "id": "basic.09_inheritance.base_construction_order",
  "learned": true,
  "title": "基类构造选择与初始化顺序",
  "standard": "c++98",
  "section": "09_inheritance",
  "kind": "language",
  "tags": [
    "inheritance",
    "base_construction_order"
  ],
  "knowledge_points": [
    "省略基类初始化器时调用可用的基类默认构造函数",
    "基类没有默认构造函数时, 派生类必须显式选择可用构造函数",
    "显式选择基类带参构造函数, 不属于虚函数重写",
    "基类构造, 派生类成员初始化, 派生类构造函数体的顺序",
    "构造函数不能声明为 virtual"
  ],
  "prerequisites": [
    "basic.09_inheritance.base_class",
    "basic.09_inheritance.virtual_function"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/constructor.html"
  ]
}
*/

#include <cassert>

int trace = 0;

struct Base {
    int value;
    Base() : value(7) { trace = trace * 10 + 1; }
    explicit Base(int n) : value(n) { trace = trace * 10 + 3; }
    /*
     * 错误用法, 不执行:
     * 构造函数不能声明为 virtual; 此例用错误声明替换上面的 Base() 定义.
     * GCC 14 诊断示例:
     * constructors cannot be declared 'virtual' [-fpermissive]
     * virtual Base();
     */
};

struct Member {
    Member() { trace = trace * 10 + 2; }
};

struct Derived : Base {
    Member member;
    // 定义 Derived 的默认构造函数; 未写基类初始化器, 隐式调用 Base().
    Derived() { trace = trace * 10 + 3; }
    // 定义 Derived(int), 用基类初始化器 Base(n) 初始化基类子对象.
    // Base(n) 选择基类构造函数, 不涉及虚函数重写
    explicit Derived(int n) : Base(n) { trace = trace * 10 + 1; }
};

struct RequiredBase {
    int value;
    // 声明了带参构造函数, 编译器就不会自动提供 RequiredBase().
    explicit RequiredBase(int n) : value(n) {}
};

struct ExplicitDerived : RequiredBase {
    /*
     * 错误用法, 不执行:
     * 省略基类初始化器会调用 RequiredBase(), 但它没有默认构造函数; 此例替换下面的构造函数.
     * GCC 14 诊断示例:
     * no matching function for call to 'RequiredBase::RequiredBase()'
     * ExplicitDerived() {}
     */
    // 子类可以有默认构造函数, 同时显式调用父类的带参构造函数.
    ExplicitDerived() : RequiredBase(10) {}
};

int main() {
    // 1: 执行基类构造函数体, 2: 执行子类成员初始化 --> member 的构造函数体, 3: 执行派生类构造函数体.
    Derived object_1;
    assert(object_1.value == 7);
    assert(trace == 123);

    trace = 0;
    Derived object_2(10);
    assert(object_2.value == 10);
    assert(trace == 321);

    ExplicitDerived object_3;
    assert(object_3.value == 10);
}

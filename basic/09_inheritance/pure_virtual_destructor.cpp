/* demo-meta
{
  "id": "basic.09_inheritance.pure_virtual_destructor",
  "learned": true,
  "title": "纯虚析构函数仍须定义",
  "standard": "c++98",
  "section": "09_inheritance",
  "kind": "language",
  "tags": [
    "inheritance",
    "pure_virtual_destructor"
  ],
  "knowledge_points": [
    "纯虚析构函数使基类成为抽象类",
    "纯虚析构函数必须提供类外定义",
    "隐式生成的派生类析构函数也能覆盖基类纯虚析构函数"
  ],
  "prerequisites": [
    "basic.09_inheritance.abstract_class",
    "basic.09_inheritance.virtual_destructor"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/destructor.html",
    "https://en.cppreference.com/w/cpp/language/abstract_class.html"
  ]
}
*/

#include <cassert>

struct Base {
    int& trace;
    explicit Base(int& result) : trace(result) {}
    // 声明 Base 的纯虚析构函数 ~Base, 纯说明符为 = 0.
    virtual ~Base() = 0;
};

// 在类外定义 Base::~Base; 纯虚声明与函数体不能写在同一条声明中.
// 销毁派生对象时仍会执行此函数体, 所以必须有定义.
Base::~Base() { trace = trace * 10 + 2; }

struct Derived : Base {
    explicit Derived(int& result) : Base(result) {}
    virtual ~Derived() { trace = trace * 10 + 1; }
};

struct ImplicitDestructor : Base {
    explicit ImplicitDestructor(int& result) : Base(result) {}
    // 编译器隐式生成的析构函数也会覆盖 Base::~Base, 此类可实例化.
};

int main() {
    int trace = 0;
    /*
     * 错误用法, 不执行:
     * Base 的析构函数即使已有类外定义, 纯虚声明仍使 Base 成为抽象类.
     * GCC 14 诊断示例:
     * cannot declare variable 'abstract_object' to be of abstract type 'Base'
     * Base abstract_object(trace);
     */
    Base* object = new Derived(trace);
    delete object;
    assert(trace == 12);

    trace = 0;
    Base* implicit_object = new ImplicitDestructor(trace);
    delete implicit_object;
    assert(trace == 2);
}

/* demo-meta
{
  "id": "basic.09_inheritance.virtual_destructor",
  "learned": true,
  "title": "通过基类指针析构",
  "standard": "c++98",
  "section": "09_inheritance",
  "kind": "language",
  "tags": [
    "inheritance",
    "virtual_destructor"
  ],
  "prerequisites": [
    "basic.09_inheritance.virtual_function",
    "basic.08_lifetime.new_delete",
    "basic.08_lifetime.destructor"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/destructor.html"
  ],
  "knowledge_points": [
    "基类虚析构函数",
    "基类指针持有派生对象",
    "delete 触发派生类析构"
  ]
}
*/

#include <cassert>

class Base {
   public:
    // 定义 Base 的虚析构函数 ~Base.
    virtual ~Base() {}
};
class Derived : public Base {
    bool& destroyed_;

   public:
    explicit Derived(bool& destroyed) : destroyed_(destroyed) {}
    virtual ~Derived() { destroyed_ = true; }
};

int main() {
    bool destroyed = false;
    Base* object = new Derived(destroyed);
    // 基类析构为 virtual, 通过 Base* 删除时也会先调用 Derived 的析构.
    // Derived 类析构函数 ~Derived 重写 Base 类析构函数 ~Base.
    // 注意: 重写不会跳过基类析构. 这里 delete object; 会先执行 ~Derived(), 再执行 ~Base().
    delete object;
    assert(destroyed == true);
}

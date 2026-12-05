/* demo-meta
{
  "id": "basic.09_inheritance.protected_members",
  "learned": true,
  "title": "protected 成员与派生类接口",
  "standard": "c++98",
  "section": "09_inheritance",
  "kind": "language",
  "tags": [
    "inheritance",
    "protected_members"
  ],
  "knowledge_points": [
    "基类的 protected 状态",
    "派生类成员访问受保护成员",
    "通过公有接口读写状态"
  ],
  "prerequisites": [
    "basic.09_inheritance.base_class",
    "basic.07_classes.encapsulation"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/access.html"
  ]
}
*/

#include <cassert>

class Base {
   protected:
    // 声明 protected int 数据成员 value_, 也称受保护成员.
    int value_;
    explicit Base(int value) : value_(value) {}
};
class Counter : public Base {
   public:
    explicit Counter(int value) : Base(value) {}
    // 派生类成员可以直接访问继承的 protected 数据.
    void add(int amount) { value_ += amount; }
    int value() const { return value_; }
};
int main() {
    Counter counter(3);
    counter.add(4);
    assert(counter.value() == 7);
    /*
     * 错误用法, 不执行:
     * main 不能直接访问 Base 的 protected 成员, 应通过 Counter 的公有接口访问.
     * GCC 14 诊断示例:
     * 'int Base::value_' is protected within this context
     * counter.value_ = 9;
     */
}

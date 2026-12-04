/* demo-meta
{
  "id": "basic.07_classes.encapsulation",
  "learned": true,
  "title": "类的封装与成员函数",
  "standard": "c++98",
  "section": "07_classes",
  "kind": "language",
  "tags": [
    "classes",
    "encapsulation"
  ],
  "prerequisites": [
    "basic.07_classes.struct",
    "basic.04_functions.value_parameters"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/classes.html"
  ],
  "knowledge_points": [
    "class 私有数据",
    "public 接口",
    "成员函数读写对象状态"
  ]
}
*/

#include <cassert>

// 用 class 定义类 Counter.
class Counter {
    // class 中默认访问权限为 private, 通过 public 接口维护内部状态.
    int value_;

   public:
    // public 是访问说明符, 后续成员具有公有访问权限.
    Counter() : value_(0) {}
    void increment() { ++value_; }
    int value() const { return value_; }
};

int main() {
    Counter counter;
    counter.increment();
    counter.increment();
    assert(counter.value() == 2);
}

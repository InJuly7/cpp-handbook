/* demo-meta
{
  "id": "basic.07_classes.this_pointer",
  "learned": false,
  "title": "this 指针与链式调用",
  "standard": "c++98",
  "section": "07_classes",
  "kind": "language",
  "tags": [
    "classes",
    "this_pointer"
  ],
  "prerequisites": [
    "basic.07_classes.constructor",
    "basic.04_functions.reference_return",
    "basic.06_pointers.address_dereference"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/this.html"
  ],
  "knowledge_points": [
    "this 指向当前对象",
    "返回 *this 的引用",
    "链式成员调用"
  ]
}
*/

#include <cassert>

class Counter {
    int value_;

   public:
    Counter() : value_(0) {}
    // 定义成员函数 add, 形参 value 为 int, 返回类型为 Counter 左值引用.
    Counter& add(int value) {
        // 用 this->value_ 访问当前对象的数据成员 value_, 对它执行加 value 的复合赋值.
        this->value_ += value;
        // this 指向当前对象, *this 解引用得到当前对象; return *this 返回该对象的引用.
        return *this;
    }
    int value() const { return value_; }
};

int main() {
    Counter counter;
    // add 中的 this 指向 counter; 返回的引用使 same 也绑定到 counter.
    Counter& same = counter.add(2);
    assert(counter.value() == 2);
    same.add(3);
    assert(counter.value() == 5);

    // counter.add(4) 返回 counter 的引用, 随后的 .add(1) 继续修改 counter.
    counter.add(4).add(1);
    assert(counter.value() == 10 && same.value() == 10);
}

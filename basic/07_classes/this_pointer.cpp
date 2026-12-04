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
    "basic.04_functions.reference_parameters"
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
    Counter& add(int value) {
        // 用 this->value_ 访问当前对象的数据成员 value_, 对它执行加 value 的复合赋值.
        this->value_ += value;
        // this 指向当前对象; 返回 *this 的引用, 下一次 add 继续作用于同一对象.
        return *this;
    }
    int value() const { return value_; }
};

int main() {
    Counter counter;
    counter.add(2).add(3);
    assert(counter.value() == 5);
}

/* demo-meta
{
  "id": "advanced.object_model.delegating_constructors",
  "learned": false,
  "title": "委托构造函数",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "delegating_constructors"
  ],
  "knowledge_points": [
    "同类构造函数委托",
    " 目标构造函数先初始化",
    " 统一默认参数状态"
  ],
  "prerequisites": [
    "basic.07_classes.constructor"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/initializer_list.html"
  ]
}
*/

#include <cassert>

class Counter {
    int value_;

   public:
    explicit Counter(int value) : value_(value) {}
    // 委托给同类的带参构造, 目标构造先完成对象初始化.
    // 定义 Counter 的默认构造函数, 用 Counter(3) 委托给同类的带参构造函数.
    Counter() : Counter(3) {}
    int value() const { return value_; }
};
int main() {
    Counter default_value;
    Counter custom(7);
    assert(default_value.value() == 3 && custom.value() == 7);
}

/* demo-meta
{
  "id": "basic.07_classes.explicit_conversion",
  "learned": false,
  "title": "explicit 构造函数",
  "standard": "c++98",
  "section": "07_classes",
  "kind": "language",
  "tags": [
    "classes",
    "explicit_conversion"
  ],
  "prerequisites": [
    "basic.07_classes.constructor"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/explicit.html"
  ],
  "knowledge_points": [
    "explicit 单参数构造函数",
    "直接构造",
    "显式创建临时对象"
  ]
}
*/

#include <cassert>

class Count {
    int value_;

   public:
    // explicit 让这个单参数构造函数用于显式构造.
    explicit Count(int value) : value_(value) {}
    int value() const { return value_; }
};

int main() {
    Count direct(3);
    Count converted = Count(5);
    assert(direct.value() == 3 && converted.value() == 5);
    // Count implicit = 3; // explicit 要求显式构造.
}

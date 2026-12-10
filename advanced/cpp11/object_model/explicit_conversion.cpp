/* demo-meta
{
  "id": "advanced.object_model.explicit_conversion",
  "learned": true,
  "title": "显式类型转换函数",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "explicit_conversion"
  ],
  "knowledge_points": [
    "explicit operator bool",
    " 条件上下文转换",
    " 显式 static_cast 转换"
  ],
  "prerequisites": [
    "basic.07_classes.explicit_conversion",
    "advanced.metaprogramming.type_traits"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/explicit.html"
  ]
}
*/

#include <cassert>
#include <type_traits>

class Flag {
    bool value_;

   public:
    explicit Flag(bool value) : value_(value) {}
    // 定义显式转换函数 operator bool, 它是 const 成员函数, 转换目标类型是 bool.
    explicit operator bool() const { return value_; }
};
int main() {
    Flag flag(true);
    bool entered = false;
    // explicit operator bool 可用于 if 等条件上下文, 也可由 static_cast 显式调用.
    // 可以按上下文转换
    if (flag) {
        entered = true;
    }
    // 不可以隐式转换
    static_assert(!std::is_convertible<Flag, bool>::value, "explicit conversion");
    assert(entered && static_cast<bool>(flag));
}

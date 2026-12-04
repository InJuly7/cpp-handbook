/* demo-meta
{
  "id": "advanced.object_model.inline_variables",
  "learned": false,
  "title": "inline 变量与静态成员",
  "standard": "c++17",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "inline_variables"
  ],
  "knowledge_points": [
    "inline constexpr 命名空间变量",
    " inline static 类成员",
    " 多个对象共享静态状态"
  ],
  "prerequisites": [
    "basic.07_classes.static_member",
    "advanced.constant_evaluation.constexpr_function"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/inline.html"
  ]
}
*/

#include <cassert>

inline constexpr int step = 2;
// inline static 数据成员可在类内直接定义并初始化.
struct Counter {
    inline static int total = 0;
};
int main() {
    Counter first;
    Counter second;
    first.total += step;
    assert(second.total == 2);
    // inline 变量可在多个翻译单元中保持一致定义.
}

/* demo-meta
{
  "id": "advanced.object_model.defaulted_functions",
  "learned": false,
  "title": "显式默认特殊成员函数",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "defaulted_functions"
  ],
  "knowledge_points": [
    "= default 请求默认实现",
    " 默认构造",
    " 默认拷贝构造与赋值"
  ],
  "prerequisites": [
    "basic.08_lifetime.copy_constructor",
    "basic.08_lifetime.copy_assignment",
    "advanced.type_system.list_initialization"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/default_constructor.html"
  ]
}
*/

#include <cassert>

struct Value {
    int number;
    // 显式请求编译器生成默认特殊成员函数, 拷贝操作按成员执行.
    // 用 = default 显式默认化 Value 的默认构造, 拷贝构造和拷贝赋值函数.
    Value() = default;
    Value(const Value&) = default;
    Value& operator=(const Value&) = default;
};
int main() {
    Value first{};
    first.number = 7;
    Value second(first);
    Value third{};
    third = second;
    assert(first.number == 7 && third.number == 7);
}

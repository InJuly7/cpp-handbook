/* demo-meta
{
  "id": "advanced.type_system.object_or_function_declaration",
  "learned": true,
  "title": "空花括号构造与函数声明",
  "standard": "c++11",
  "section": "type_system",
  "kind": "language",
  "tags": [
    "type_system",
    "object_or_function_declaration"
  ],
  "knowledge_points": [
    "空圆括号可声明函数",
    "空花括号构造对象",
    "is_function 区分声明类型"
  ],
  "prerequisites": [
    "advanced.type_system.list_initialization",
    "advanced.metaprogramming.type_traits",
    "advanced.type_system.decltype"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/initialization.html"
  ]
}
*/

#include <cassert>
#include <type_traits>

struct Counter {
    int value = 0;
    // 显式要求编译器生成无参构造函数
    Counter() = default;
    // 编译器就不会再自动声明无参构造函数
    Counter(int initial_value) : value(initial_value) {}
};
// 类型名后接名字和空圆括号是函数声明; 用空花括号定义对象.
// 声明无形参的函数 declaration, 返回类型为 Counter.
// 注意这不是变量
Counter declaration();
int main() {
    // 定义 Counter 对象 object_, 用 3 直接初始化它.
    Counter object_(3);
    assert(object_.value == 3);
    Counter object{};
    // 用 std::is_function 查询 decltype(declaration) 是否为函数类型.
    static_assert(std::is_function<decltype(declaration)>::value, "function declaration");
    static_assert(std::is_same<decltype(object), Counter>::value, "object definition");
    assert(object.value == 0);
}

/* demo-meta
{
  "id": "advanced.type_system.list_conversion_constructor",
  "learned": true,
  "title": "列表重载与拷贝移动构造的选择",
  "standard": "c++11",
  "section": "type_system",
  "kind": "language",
  "tags": [
    "type_system",
    "list_conversion_constructor"
  ],
  "knowledge_points": [
    "圆括号分别选择拷贝和移动构造",
    "显式转换后的花括号选择列表构造函数",
    "以对象状态验证选中的重载"
  ],
  "prerequisites": [
    "advanced.type_system.initializer_list",
    "advanced.object_model.move_semantics",
    "advanced.type_system.initializer_constructor_priority",
    "advanced.object_model.noexcept",
    "basic.07_classes.explicit_conversion"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/list_initialization.html"
  ]
}
*/

#include <cassert>
#include <initializer_list>
#include <utility>

struct Token {
    enum Route { direct, copied, moved, listed };
    Route route;
    Token() : route(direct) {}
    Token(const Token&) : route(copied) {}
    // 指向 token 类型的右值引用
    Token(Token&&) noexcept : route(moved) {}
    Token(std::initializer_list<long double>) : route(listed) {}
    operator float() const { return 1.0f; }
};
int main() {
    // 调用 Token()
    Token source;
    assert(source.route == Token::direct);
    // 调用 Token(const Token&)
    Token copy(source);
    assert(copy.route == Token::copied);
    // 先转为数值再放入花括号, 使该调用明确选择 initializer_list 构造函数.
    // 将 source 显式转换为 float, 用含该结果的列表直接初始化 list_copy.
    Token list_copy{static_cast<float>(source)};
    assert(list_copy.route == Token::listed);
    // 调用 Token(Token&&)
    Token move(std::move(source));
    assert(move.route == Token::moved);
    // 让表达式以右值的方式引用同一个 Token 对象, 调用 operator float(), 花括号用这个值构造一个只有一个元素的列表
    // 调用 Token(std::initializer_list<long double>)
    Token list_move{static_cast<float>(std::move(source))};
    // Token single{source}; CWG2137 要求列表优先, Clang 19 对此实现有差异.
    assert(list_move.route == Token::listed);
}

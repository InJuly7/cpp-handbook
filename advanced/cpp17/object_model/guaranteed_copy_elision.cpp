/* demo-meta
{
  "id": "advanced.object_model.guaranteed_copy_elision",
  "learned": true,
  "title": "纯右值直接构造结果对象",
  "standard": "c++17",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "guaranteed_copy_elision"
  ],
  "knowledge_points": [
    "返回同类型纯右值",
    "接收返回结果时直接构造",
    "删除拷贝与移动仍可使用",
    "区分语言保证与可选优化"
  ],
  "prerequisites": [
    "advanced.object_model.deleted_functions",
    "advanced.object_model.move_semantics"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/copy_elision.html"
  ]
}
*/

#include <cassert>

class Token {
    int value_;

   public:
    explicit Token(int value) : value_(value) {}
    Token(const Token&) = delete;
    Token(Token&&) = delete;
    int value() const { return value_; }
};
// 返回同类型纯右值时直接构造最终结果对象, C++17 保证此路径无需拷贝或移动.
Token make_token() { return Token(7); }
int main() {
    // C++17 直接构造 token, 这里只调用一次 Token(int).
    // C++11 要求相关拷贝或移动构造可用, 本例将两者删除, 因此不能按 C++11 编译.
    // 这是对象初始化, 不调用赋值运算符; 也不能把可省略的构造次数当作固定保证.
    Token token = make_token();
    assert(token.value() == 7);
}

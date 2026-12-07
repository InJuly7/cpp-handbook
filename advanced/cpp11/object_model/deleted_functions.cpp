/* demo-meta
{
  "id": "advanced.object_model.deleted_functions",
  "learned": false,
  "title": "删除函数限制接口",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "deleted_functions"
  ],
  "knowledge_points": [
    "= delete 声明不可用操作",
    " 禁止拷贝",
    " 类型萃取检查可构造性"
  ],
  "prerequisites": [
    "advanced.object_model.defaulted_functions",
    "advanced.metaprogramming.type_traits"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/function.html"
  ]
}
*/

#include <cassert>
#include <type_traits>

class Token {
   public:
    Token() = default;
    // = delete 让这个操作参与接口声明, 选中它的调用在编译期报错.
    // 用 = delete 定义 Token 的拷贝构造和拷贝赋值函数为删除函数.
    Token(const Token&) = delete;
    Token& operator=(const Token&) = delete;
    int value() const { return 7; }
};
int main() {
    static_assert(!std::is_copy_constructible<Token>::value, "copy disabled");
    static_assert(!std::is_copy_assignable<Token>::value, "assignment disabled");
    Token token;
    assert(token.value() == 7);
}

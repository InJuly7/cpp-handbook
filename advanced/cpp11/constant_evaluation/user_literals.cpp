/* demo-meta
{
  "id": "advanced.constant_evaluation.user_literals",
  "learned": false,
  "title": "用户定义字面量",
  "standard": "c++11",
  "section": "constant_evaluation",
  "kind": "language",
  "tags": [
    "constant_evaluation",
    "user_literals"
  ],
  "knowledge_points": [
    "以下划线开头的自定义后缀",
    " 整数字面量参数",
    " constexpr 单位转换"
  ],
  "prerequisites": [
    "advanced.constant_evaluation.constexpr_function"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/user_literal.html"
  ]
}
*/

#include <cassert>

// 用户自定义字面量运算符接收后缀前的整数, 这里统一转换为秒.
// 定义整数用户自定义字面量运算符 operator"" _minutes.
constexpr unsigned long long operator"" _minutes(unsigned long long value) { return value * 60; }
int main() {
    // 用用户自定义字面量 3_minutes 初始化 seconds.
    constexpr unsigned long long seconds = 3_minutes;
    static_assert(seconds == 180, "unit conversion");
}

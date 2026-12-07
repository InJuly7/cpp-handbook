/* demo-meta
{
  "id": "advanced.constant_evaluation.const_and_constexpr",
  "learned": false,
  "title": "const 与常量表达式",
  "standard": "c++11",
  "section": "constant_evaluation",
  "kind": "language",
  "tags": [
    "constant_evaluation",
    "const_and_constexpr"
  ],
  "knowledge_points": [
    "const 对象可由普通函数初始化",
    "constexpr 初始化要求常量表达式",
    "constexpr 值用于静态断言"
  ],
  "prerequisites": [
    "basic.01_values.constants",
    "advanced.constant_evaluation.constexpr_function"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/constant_expression.html"
  ]
}
*/

#include <cassert>

int current_value() { return 5; }
int main() {
    // const 只要求初始化后保持值不变, constexpr 还要求初值可作常量表达式.
    // 用普通函数 current_value() 的返回值初始化 const int 对象 runtime_value.
    const int runtime_value = current_value();
    constexpr int compile_time_value = 7;
    static_assert(compile_time_value == 7, "constant expression");
    assert(runtime_value == 5);
    /*
     * 错误用法, 不执行:
     * current_value 不是 constexpr 函数, 调用结果不能初始化此 constexpr 变量.
     * GCC 14 诊断示例:
     * call to non-'constexpr' function 'int current_value()'
     * constexpr int invalid = current_value();
     */
}

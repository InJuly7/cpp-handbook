/* demo-meta
{
  "id": "advanced.type_system.auto_deduction_contexts",
  "learned": true,
  "title": "返回值和泛型形参中的 auto 推导",
  "standard": "c++14",
  "section": "type_system",
  "kind": "language",
  "tags": [
    "type_system",
    "auto_deduction_contexts"
  ],
  "knowledge_points": [
    "auto 返回值从有类型的 return 表达式推导",
    "泛型形参也需要可推导的实参类型",
    "裸花括号在这些上下文中缺少类型",
    "有类型的列表可用于容器赋值"
  ],
  "prerequisites": [
    "advanced.type_system.return_deduction",
    "advanced.lambdas.generic_lambda",
    "advanced.type_system.auto_brace_deduction"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/auto.html"
  ]
}
*/

#include <cassert>
#include <initializer_list>
#include <vector>

// 根据 return 后的表达式, make_values 的返回类型推导为 std::vector<int>.
auto make_values() { return std::vector<int>{2, 4}; }

int main() {
    auto values = make_values();
    auto reset = [&values](const auto& replacement) { values = replacement; };

    // 这里的 auto 把 list 推导为 std::initializer_list<int>.
    // reset(list) 中 replacement 绑定到 list,
    // values 调用列表赋值运算符.
    auto list = {3, 5, 7};
    reset(list);
    assert(values.size() == 3 && values[2] == 7);

    // 这次 replacement 绑定到临时 vector, values 复制它的内容.
    reset(std::vector<int>{9});
    assert(values.size() == 1 && values[0] == 9);
    // 此泛型形参无法从裸花括号列表 {3, 5} 推导出类型.
    /*
     * 错误用法, 不执行:
     * {3, 5} 本身没有类型, 无法推导 replacement 中的 auto.
     * GCC 14 诊断示例:
     * no match for call to '(main()::<lambda(const auto:1&)>) (<brace-enclosed initializer list>)'
     * reset({3, 5});
     */
    /*
     * 错误用法, 不执行:
     * 在命名空间作用域定义 make_list 时, return {3, 5} 无法推导 auto 返回类型.
     * auto 返回类型推导没有 auto 变量拷贝列表初始化时的 initializer_list 特殊规则.
     * GCC 14 诊断示例:
     * returning initializer list
     * auto make_list() { return {3, 5}; }
     */
}

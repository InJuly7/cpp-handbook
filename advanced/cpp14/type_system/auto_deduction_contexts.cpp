/* demo-meta
{
  "id": "advanced.type_system.auto_deduction_contexts",
  "learned": false,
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

auto make_values() { return std::vector<int>{2, 4}; }
int main() {
    auto values = make_values();
    auto reset = [&values](const auto& replacement) { values = replacement; };
    // 先建立有类型的列表对象, 泛型形参即可据此推导, 再调用容器的列表赋值.
    auto list = {3, 5, 7};
    reset(list);
    assert(values.size() == 3 && values[2] == 7);
    reset(std::vector<int>{9});
    assert(values.size() == 1 && values[0] == 9);
    /*
     * 错误用法, 不执行:
     * 裸花括号不能为泛型 Lambda 的 auto 形参推导类型.
     * GCC 14 诊断示例:
     * no match for call to '(main()::<lambda(const auto:1&)>) (<brace-enclosed initializer list>)'
     * reset({3, 5});
     */
    /*
     * 错误用法, 不执行:
     * 此函数应定义在命名空间作用域, 但裸花括号仍不能用于推导 auto 返回类型.
     * GCC 14 诊断示例:
     * returning initializer list
     * auto make_list() { return {3, 5}; }
     */
}

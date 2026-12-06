/* demo-meta
{
  "id": "basic.10_templates.function_template",
  "learned": true,
  "title": "函数模板与参数推导",
  "standard": "c++98",
  "section": "10_templates",
  "kind": "language",
  "tags": [
    "templates",
    "function_template"
  ],
  "prerequisites": [
    "basic.04_functions.overloading",
    "basic.02_operators.conditional"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/function_template.html"
  ],
  "knowledge_points": [
    "template 类型参数",
    "从实参推导类型",
    "显式指定模板实参"
  ]
}
*/

#include <cassert>

// 定义函数模板 larger, T 是类型模板形参, 形参 a, b 和返回值的类型都是 T.
// T 是类型参数, 调用时确定为 int, double 等; 两个形参使用同一个 T.
template <class T>
T larger(T a, T b) {
    return a < b ? b : a;
}

int main() {
    // 形参 T, T, 实参 int, int --> T: int
    assert(larger(2, 5) == 5);
    // 1.5, 0.5 无后缀时均为 double, 因而推导 T 为 double.
    // 形参 T, T, 实参 double, double --> T: double
    assert(larger(1.5, 0.5) == 1.5);
    // 显式指定 T 为 double, 允许 int 实参先转换为 double.
    /*
     * 错误用法, 不执行:
     * 两个实参分别推导出 int 和 double, 同一个模板形参 T 的推导发生冲突.
     * GCC 14 诊断示例:
     * no matching function for call to 'larger(int, double)'
     * larger(2, 3.5);
     */
    // 显式指定 T: double, 形参 double, double, 实参 int, double --> int 转换为 double
    assert(larger<double>(2, 3.5) == 3.5);
}

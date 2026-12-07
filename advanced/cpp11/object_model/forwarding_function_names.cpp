/* demo-meta
{
  "id": "advanced.object_model.forwarding_function_names",
  "learned": false,
  "title": "转发重载函数和函数模板",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "forwarding_function_names"
  ],
  "knowledge_points": [
    "目标函数指针类型可筛选重载集",
    "转发前显式提供函数签名",
    "显式模板实参确定函数实例",
    "static_cast 使用目标签名消除歧义"
  ],
  "prerequisites": [
    "advanced.object_model.perfect_forwarding",
    "basic.04_functions.function_pointer"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/overloaded_address.html"
  ]
}
*/

#include <cassert>
#include <utility>

int transform(int value) { return value + 2; }
int transform(int value, int offset) { return value + offset; }
template <class T>
T double_value(T value) {
    return value + value;
}
using Function = int (*)(int);
int apply(Function function) { return function(4); }
template <class T>
int relay(T&& function) {
    return apply(std::forward<T>(function));
}
int main() {
    int direct = apply(transform);
    // 先给出目标函数指针签名, 从重载集中选出唯一函数, 再参与模板推导.
    // 用重载名 transform 初始化 Function 类型的函数指针 selected, 按目标签名选定重载.
    Function selected = transform;
    int forwarded = relay(selected);
    int cast = relay(static_cast<Function>(transform));
    // 函数模板先确定实例, 或通过 static_cast 的目标签名推导实例.
    int instantiated = relay(double_value<int>);
    int deduced_instance = relay(static_cast<Function>(double_value));
    assert(direct == 6 && forwarded == 6 && cast == 6);
    assert(instantiated == 8 && deduced_instance == 8);
    /*
     * 错误用法, 不执行:
     * transform 是重载集, 缺少目标签名时无法确定转发模板的 T.
     * GCC 14 诊断示例:
     * no matching function for call to 'relay(<unresolved overloaded function type>)'
     * relay(transform);
     */
}

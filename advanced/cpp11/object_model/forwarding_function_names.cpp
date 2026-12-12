/* demo-meta
{
  "id": "advanced.object_model.forwarding_function_names",
  "learned": true,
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
    "static_cast 使用目标签名消除歧义",
    "用枚举核对 T 是函数指针左值引用, 函数指针类型还是函数左值引用"
  ],
  "prerequisites": [
    "advanced.object_model.perfect_forwarding",
    "basic.04_functions.function_pointer",
    "advanced.metaprogramming.is_same"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/overloaded_address.html",
    "https://en.cppreference.com/w/cpp/language/template_argument_deduction.html"
  ]
}
*/

#include <cassert>
#include <type_traits>
#include <utility>

int transform(int value) { return value + 2; }
int transform(int value, int offset) { return value + offset; }
template <class T>
T double_value(T value) {
    return value + value;
}
using Function = int (*)(int);
int apply(Function function) { return function(4); }

enum class DeducedType { pointer_lvalue_ref, pointer, function_lvalue_ref, other };

struct RelayResult {
    int value;
    DeducedType deduced_type;
};

template <class T>
RelayResult relay(T&& function) {
    // 比较推导出的 T, 并用枚举记录匹配的类型.
    DeducedType deduced_type = DeducedType::other;
    if (std::is_same<T, Function&>::value) {
        deduced_type = DeducedType::pointer_lvalue_ref;
    } else if (std::is_same<T, Function>::value) {
        deduced_type = DeducedType::pointer;
    } else if (std::is_same<T, int (&)(int)>::value) {
        // int (&)(int) 是函数的左值引用, 该函数接收 int 并返回 int.
        deduced_type = DeducedType::function_lvalue_ref;
    }
    return {apply(std::forward<T>(function)), deduced_type};
}
int main() {
    // transform 实参可以转换为 int(*)(int) 类型
    int direct = apply(transform);
    assert(direct == 6);

    // 先给出目标函数指针签名, 从重载集中选出唯一函数, 再参与模板推导.
    // 用重载名 transform 初始化 Function 类型的函数指针 selected, 按目标签名选定重载.
    Function selected = transform;
    RelayResult forwarded = relay(selected);
    assert(forwarded.value == 6);
    assert(forwarded.deduced_type == DeducedType::pointer_lvalue_ref);

    int (&ref)(int) = transform;
    RelayResult result = relay(ref);
    assert(result.value == 6);
    assert(result.deduced_type == DeducedType::function_lvalue_ref);

    RelayResult cast = relay(static_cast<Function>(transform));
    assert(cast.value == 6);
    assert(cast.deduced_type == DeducedType::pointer);

    // 函数模板先确定实例, 或通过 static_cast 的目标签名推导实例.
    RelayResult instantiated = relay(double_value<int>);
    assert(instantiated.value == 8);
    assert(instantiated.deduced_type == DeducedType::function_lvalue_ref);

    RelayResult deduced_instance = relay(static_cast<Function>(double_value));
    assert(deduced_instance.value == 8);
    assert(deduced_instance.deduced_type == DeducedType::pointer);
    /*
     * 错误用法, 不执行:
     * transform 是重载集, 缺少目标签名时无法确定转发模板的 T.
     * GCC 14 诊断示例:
     * no matching function for call to 'relay(<unresolved overloaded function type>)'
     * relay(transform);
     */
}

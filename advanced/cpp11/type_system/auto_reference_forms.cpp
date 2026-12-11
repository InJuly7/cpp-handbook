/* demo-meta
{
  "id": "advanced.type_system.auto_reference_forms",
  "learned": true,
  "title": "auto 引用形式与退化规则",
  "standard": "c++11",
  "section": "type_system",
  "kind": "language",
  "tags": [
    "type_system",
    "auto_reference_forms"
  ],
  "knowledge_points": [
    "auto&& 对左值折叠为左值引用",
    "auto&& 绑定右值",
    "auto 按值使数组和函数退化",
    "auto& 保留数组和函数类型"
  ],
  "prerequisites": [
    "advanced.type_system.auto_deduction",
    "advanced.object_model.reference_collapsing",
    "advanced.metaprogramming.is_same"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/auto.html"
  ]
}
*/

#include <cassert>
#include <type_traits>

int twice(int value) { return value * 2; }
int main() {
    int value = 4;
    const int fixed = 5;
    // auto&& 按初始化表达式的值类别推导并折叠引用. 按值推导会让数组和函数退化, auto& 则保留它们的类型.
    // 用 auto&& 定义 left, constant 和 temporary, 分别绑定到 value, fixed 和由 6 实体化的临时对象.
    auto&& left = value;
    // 保留fixed 的 顶层 const
    auto&& constant = fixed;
    auto&& temporary = 6;
    static_assert(std::is_same<decltype(left), int&>::value, "lvalue");
    static_assert(std::is_same<decltype(constant), const int&>::value, "const lvalue");
    static_assert(std::is_same<decltype(temporary), int&&>::value, "rvalue");
    const char text[] = "sun";
    // 用 auto 从 text 推导出指针类型, 用 auto& 从 text 推导出数组引用类型.
    // const char[4] 数组按值推导时退化为 const char*, 不是指向整个数组的指针.
    auto pointer = text;
    auto& array = text;
    static_assert(std::is_same<decltype(pointer), const char*>::value, "array decay");
    static_assert(std::is_same<decltype(array), const char(&)[4]>::value, "array reference");
    // 函数类型 int(int) 退化为函数指针类型 int(*)(int)
    auto function_pointer = twice;
    auto& function = twice;
    static_assert(std::is_same<decltype(function_pointer), int (*)(int)>::value, "function decay");
    static_assert(std::is_same<decltype(function), int (&)(int)>::value, "function reference");
    left = 7;
    assert(value == 7 && temporary == 6 && function(3) == 6);
}

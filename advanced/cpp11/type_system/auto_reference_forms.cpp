/* demo-meta
{
  "id": "advanced.type_system.auto_reference_forms",
  "learned": false,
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
    "advanced.object_model.forwarding_references"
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
    // auto&& 依实参类别折叠引用; 值形式 auto 会让数组和函数退化, auto& 则保留它们.
    auto&& left = value;
    auto&& constant = fixed;
    auto&& temporary = 6;
    static_assert(std::is_same<decltype(left), int&>::value, "lvalue");
    static_assert(std::is_same<decltype(constant), const int&>::value, "const lvalue");
    static_assert(std::is_same<decltype(temporary), int&&>::value, "rvalue");
    const char text[] = "sun";
    auto pointer = text;
    auto& array = text;
    auto function_pointer = twice;
    auto& function = twice;
    static_assert(std::is_same<decltype(pointer), const char*>::value, "array decay");
    static_assert(std::is_same<decltype(array), const char(&)[4]>::value, "array reference");
    static_assert(std::is_same<decltype(function_pointer), int (*)(int)>::value, "function decay");
    static_assert(std::is_same<decltype(function), int (&)(int)>::value, "function reference");
    left = 7;
    assert(value == 7 && temporary == 6 && function(3) == 6);
}

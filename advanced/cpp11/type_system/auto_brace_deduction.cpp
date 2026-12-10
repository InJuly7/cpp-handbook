/* demo-meta
{
  "id": "advanced.type_system.auto_brace_deduction",
  "learned": true,
  "title": "auto 的直接列表和复制列表推导",
  "standard": "c++11",
  "section": "type_system",
  "kind": "language",
  "tags": [
    "type_system",
    "auto_brace_deduction"
  ],
  "knowledge_points": [
    "单元素直接列表推导为元素类型",
    "复制列表推导 initializer_list",
    "initializer_list 形参可推导元素类型",
    "普通 T 形参需要有类型的实参"
  ],
  "prerequisites": [
    "advanced.type_system.auto_deduction",
    "advanced.type_system.initializer_list",
    "advanced.metaprogramming.is_same"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/auto.html",
    "https://en.cppreference.com/w/cpp/language/template_argument_deduction.html"
  ]
}
*/

#include <cassert>
#include <initializer_list>
#include <type_traits>

template <class T>
T total(std::initializer_list<T> values) {
    T sum{};
    for (const T& value : values) {
        sum += value;
    }
    return sum;
}
template <class T>
int count(T values) {
    return static_cast<int>(values.size());
}
int main() {
    // 采用 N3922 缺陷修正后的规则, 当前编译器也将其应用于 C++11.
    // 用 {8} 直接列表初始化 scalar. 直接列表的 auto 推导为 int
    auto scalar{8};
    // 用 {8} 复制列表初始化 = list, auto 推导出 std::initializer_list<int>.
    auto list = {8};
    static_assert(std::is_same<decltype(scalar), int>::value, "direct list");
    static_assert(std::is_same<decltype(list), std::initializer_list<int>>::value, "copy list");
    // 用 {2, 3, 4} 调用 total, 从各元素推导出 std::initializer_list<T> 中的 T 为 int.
    int sum = total({2, 3, 4});
    int typed_count = count(std::initializer_list<int>{2, 3});
    int typed_count_ = count<std::initializer_list<int>>({2, 3});
    assert(sum == 9 && typed_count == 2 && typed_count_ == 2 && scalar == *list.begin());
    /*
     * 错误用法, 不执行:
     * 裸花括号不能为普通 T 形参推导类型.
     * GCC 14 诊断示例:
     * no matching function for call to 'count(<brace-enclosed initializer list>)'
     * count({2, 3});
     */
}

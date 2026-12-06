/* demo-meta
{
  "id": "basic.10_templates.deduction_value_cv",
  "learned": true,
  "title": "按值推导中的限定符层次",
  "standard": "c++98",
  "section": "10_templates",
  "kind": "language",
  "tags": [
    "10_templates",
    "deduction_value_cv"
  ],
  "knowledge_points": [
    "按值推导移除顶层 const 和 volatile",
    "指针所指对象的 const 得到保留",
    "副本可独立修改"
  ],
  "prerequisites": [
    "basic.10_templates.function_template",
    "basic.06_pointers.const_pointer_copy"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/template_argument_deduction.html"
  ]
}
*/

#include <cassert>

template <class A, class B>
struct Same {
    enum { value = false };
};
// 偏特化: 只匹配两个类型相同的情况
template <class A>
struct Same<A, A> {
    enum { value = true };
};
template <class Expected, class T>
bool value_is(T) {
    return Same<Expected, T>::value;
}
template <class T>
T increment_copy(T value) {
    return ++value;
}
int main() {
    const int fixed = 8;
    const int& alias = fixed;
    volatile int observed = 8;
    const int* const pointer = &fixed;
    // 按值推导忽略顶层 const/volatile, 副本可独立修改.
    // 形参 T, 实参 const int --> T: int
    assert(value_is<int>(fixed));
    // 形参 T, 实参 alias 引用的 const int 对象 --> T: int
    assert(value_is<int>(alias));
    // 形参 T, 实参 volatile int --> T: int
    assert(value_is<int>(observed));
    // 指针自身的 const 被忽略, 所指对象的 const 仍是类型的一部分.
    // 形参 T, 实参 const int* const --> T: const int*
    assert(value_is<const int*>(pointer));
    // 形参 T, 实参 const int --> T: int
    int changed = increment_copy(fixed);
    assert(changed == 9 && fixed == 8);
}

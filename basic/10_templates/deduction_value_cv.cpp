/* demo-meta
{
  "id": "basic.10_templates.deduction_value_cv",
  "learned": false,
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
    assert(value_is<int>(fixed));
    assert(value_is<int>(alias));
    assert(value_is<int>(observed));
    // 指针自身的 const 被忽略, 所指对象的 const 仍是类型的一部分.
    assert(value_is<const int*>(pointer));
    int changed = increment_copy(fixed);
    assert(changed == 9 && fixed == 8);
}

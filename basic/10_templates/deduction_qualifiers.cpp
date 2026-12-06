/* demo-meta
{
  "id": "basic.10_templates.deduction_qualifiers",
  "learned": true,
  "title": "引用和指针形参的类型推导",
  "standard": "c++98",
  "section": "10_templates",
  "kind": "language",
  "tags": [
    "10_templates",
    "deduction_qualifiers"
  ],
  "knowledge_points": [
    "T& 保留实参的 const",
    "const T& 将 const 放在形参模式中",
    "T* 从指针推导所指类型"
  ],
  "prerequisites": [
    "basic.10_templates.function_template",
    "basic.06_pointers.pointer_const"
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
bool reference_is(T&) {
    return Same<Expected, T>::value;
}
template <class Expected, class T>
bool const_reference_is(const T&) {
    return Same<Expected, T>::value;
}
template <class Expected, class T>
bool pointee_is(T*) {
    return Same<Expected, T>::value;
}
int main() {
    int value = 6;
    const int fixed = value;
    const int& alias = fixed;
    // 形参 T&, 实参 int --> T: int
    assert(reference_is<int>(value));
    // T& 将实参的 const 推导进 T; 引用变量 alias 按所引用对象参与推导.
    // 形参 T&, 实参 const int --> T: const int
    assert(reference_is<const int>(fixed));
    // 形参 T&, 实参 alias 引用的 const int 对象 --> T: const int
    assert(reference_is<const int>(alias));
    // 形参 const T&, 实参 int --> T: int
    assert(const_reference_is<int>(value));
    // const T& 的 const 已写在形参模式里, 这里的 T 只推导为 int.
    // 形参 const T&, 实参 const int --> T: int
    assert(const_reference_is<int>(fixed));
    // 形参 T*, 实参 int* --> T: int
    assert(pointee_is<int>(&value));
    // T* 的 T 对应所指对象类型, 因而保留这里的 const. T 推导为 const int
    // 形参 T*, 实参 const int* --> T: const int
    assert(pointee_is<const int>(&fixed));
}

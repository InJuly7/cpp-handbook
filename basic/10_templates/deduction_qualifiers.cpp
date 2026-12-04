/* demo-meta
{
  "id": "basic.10_templates.deduction_qualifiers",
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

template<class A, class B> struct Same { enum { value = false }; };
template<class A> struct Same<A, A> { enum { value = true }; };
template<class Expected, class T> bool reference_is(T&) {
    return Same<Expected, T>::value;
}
template<class Expected, class T> bool const_reference_is(const T&) {
    return Same<Expected, T>::value;
}
template<class Expected, class T> bool pointee_is(T*) {
    return Same<Expected, T>::value;
}
int main() {
    int value = 6;
    const int fixed = value;
    const int& alias = fixed;
    assert(reference_is<int>(value));
    assert(reference_is<const int>(fixed));
    assert(reference_is<const int>(alias));
    assert(const_reference_is<int>(value));
    assert(const_reference_is<int>(fixed));
    assert(pointee_is<int>(&value));
    assert(pointee_is<const int>(&fixed));
}

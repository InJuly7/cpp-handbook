/* demo-meta
{
  "id": "basic.10_templates.deduction_decay",
  "learned": false,
  "title": "数组和函数实参的退化推导",
  "standard": "c++98",
  "section": "10_templates",
  "kind": "language",
  "tags": [
    "10_templates",
    "deduction_decay"
  ],
  "knowledge_points": [
    "按值形参使数组退化为指针",
    "引用形参保留数组类型和长度",
    "函数实参分别推导为指针和引用"
  ],
  "prerequisites": [
    "basic.10_templates.function_template",
    "basic.10_templates.non_type_parameter"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/template_argument_deduction.html"
  ]
}
*/

#include <cassert>
#include <cstddef>

template <class A, class B>
struct Same {
    enum { value = false };
};
template <class A>
struct Same<A, A> {
    enum { value = true };
};
// 按值推导时数组和函数退化为指针, 引用形参则保留原类型.
template <class Expected, class T>
bool by_value(T) {
    return Same<Expected, T>::value;
}
template <class Expected, class T>
bool by_reference(T&) {
    return Same<Expected, T>::value;
}
template <class T, std::size_t N>
std::size_t extent(T (&)[N]) {
    return N;
}
int square(int value) { return value * value; }
int main() {
    const char word[] = "cat";
    assert(by_value<const char*>(word));
    assert(by_reference<const char[4]>(word));
    assert(extent(word) == 4);
    assert(by_value<int (*)(int)>(square));
    assert(by_reference<int(int)>(square));
}

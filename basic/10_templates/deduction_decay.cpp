/* demo-meta
{
  "id": "basic.10_templates.deduction_decay",
  "learned": true,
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
// 偏特化: 只匹配两个类型相同的情况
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
    // 形参 T, 实参 const char[4] --> T: const char*
    assert(by_value<const char*>(word));
    // 形参 T&, 实参 const char[4] --> T: const char[4]
    assert(by_reference<const char[4]>(word));
    // 形参 T (&)[N], 实参 const char[4] --> T: const char, N: 4
    assert(extent(word) == 4);
    // 形参 T, 实参 int(int) --> T: int (*)(int)
    assert(by_value<int (*)(int)>(square));
    // 形参 T&, 实参 int(int) --> T: int(int)
    assert(by_reference<int(int)>(square));
}

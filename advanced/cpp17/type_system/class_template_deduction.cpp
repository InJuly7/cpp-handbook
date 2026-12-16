/* demo-meta
{
  "id": "advanced.type_system.class_template_deduction",
  "learned": true,
  "title": "类模板实参推导",
  "standard": "c++17",
  "section": "type_system",
  "kind": "language",
  "tags": [
    "type_system",
    "class_template_deduction"
  ],
  "knowledge_points": [
    "构造实参参与模板推导",
    " 隐式推导指引",
    " 从已有对象复制时推导类模板实参"
  ],
  "prerequisites": [
    "basic.10_templates.class_template",
    "advanced.type_system.decltype"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/class_template_argument_deduction.html"
  ]
}
*/

#include <cassert>
#include <type_traits>

template <class T>
struct Box {
    T value;
    explicit Box(T initial) : value(initial) {}
};
int main() {
    // 编译器可以自动推导类模板实参了
    // 从构造函数参数推导出 T 为 int, 可省去显式的 Box<int>.
    Box number(3);
    // 由已有 Box<int> 复制时, 类模板实参仍推导为 int.
    Box copy = number;
    static_assert(std::is_same<decltype(number), Box<int>>::value, "constructor deduction");
    static_assert(std::is_same<decltype(copy), Box<int>>::value, "copy deduction");
    assert(number.value == 3 && copy.value == 3);
}

/* demo-meta
{
  "id": "advanced.object_model.rvalue_references",
  "learned": false,
  "title": "右值引用绑定临时对象",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "rvalue_reference"
  ],
  "knowledge_points": [
    "T&& 声明右值引用",
    "右值引用可绑定字面量, 计算结果和按值返回的临时对象",
    "直接绑定延长所绑定临时对象的生命周期",
    "按实参的值类别选择引用重载"
  ],
  "prerequisites": [
    "basic.04_functions.reference_parameters",
    "basic.04_functions.const_reference",
    "basic.04_functions.overloading",
    "basic.13_strings.string_operations"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/reference.html",
    "https://en.cppreference.com/w/cpp/language/reference_initialization.html"
  ]
}
*/

#include <cassert>
#include <string>

int make_number() { return 7; }

// 定义 select_reference 的两个重载, 形参分别是 int 左值引用和 int 右值引用.
int select_reference(int&) { return 1; }
int select_reference(int&&) { return 2; }

int main() {
    // 定义 std::string 的右值引用 text, 直接绑定到临时字符串.
    // 该临时字符串在 text 的作用域内继续存活, 并可通过 text 修改.
    std::string&& text = std::string("oak");
    text += " tree";
    assert(text == "oak tree");

    // literal 绑定到由 42 初始化的临时 int, sum 绑定到由 2 + 3 初始化的临时 int.
    int&& literal = 42;
    int&& sum = 2 + 3;
    assert(literal == 42 && sum == 5);
    sum = 10;
    assert(sum == 10);

    // number 是 int 右值引用, 绑定到 make_number() 按值返回的临时 int.
    int&& number = make_number();
    number += 1;
    assert(number == 8);

    int value = 7;
    const int from_variable = select_reference(value);
    const int from_literal = select_reference(7);
    assert(from_variable == 1);
    assert(from_literal == 2);
    // literal 的声明类型是 int&&,
    // 用名字 literal 指代它绑定的对象, 表达式是左值, 由形参int& 绑定.
    const int from_named_reference = select_reference(literal);
    assert(from_named_reference == 1);
}

/* demo-meta
{
  "id": "basic.18_language_topics.member_pointer",
  "learned": true,
  "title": "成员指针",
  "standard": "c++98",
  "section": "18_language_topics",
  "kind": "language",
  "tags": [
    "language_topics",
    "member_pointer"
  ],
  "prerequisites": [
    "basic.07_classes.struct",
    "basic.04_functions.function_pointer"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/pointer.html"
  ],
  "knowledge_points": [
    "数据成员指针",
    "成员函数指针",
    ".* 访问成员",
    ".* 调用成员函数"
  ]
}
*/

#include <cassert>

struct Value {
    int data;
    int doubled() const { return data * 2; }
};

int main() {
    Value value = {3};
    Value value_ = {10};
    // 定义指向 Value 的 int 数据成员的成员指针 member, 用 &Value::data 初始化它.
    // 成员指针标识类中的成员, 使用时通过 .* 与具体对象结合.
    int Value::* member = &Value::data;
    // 定义成员函数指针 method, 指向 Value 中无形参且返回 int 的 const 成员函数.
    int (Value::*method)() const = &Value::doubled;
    value.*member = 5;
    assert(value.data == 5);
    // method 指定要调用的成员函数, value 指定调用时 this 指向的对象.
    // (value.*method)() 在 value 上调用该函数, doubled() 读取的是 value.data.
    assert((value.*method)() == 10);

    value_.*member = 20;
    assert(value_.data == 20);
    // 而 (value_.*method)() 调用时候读取的是 value_.data.
    assert((value_.*method)() == 40);

}

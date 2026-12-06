/* demo-meta
{
  "id": "basic.10_templates.class_template",
  "learned": true,
  "title": "类模板",
  "standard": "c++98",
  "section": "10_templates",
  "kind": "language",
  "tags": [
    "templates",
    "class_template"
  ],
  "prerequisites": [
    "basic.07_classes.constructor",
    "basic.04_functions.const_reference"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/class_template.html"
  ],
  "knowledge_points": [
    "类模板定义",
    "按类型实例化",
    "const 引用读取保存的值"
  ]
}
*/

#include <cassert>
#include <string>

// 定义类模板 Box, T 是类型模板形参.
// T 作为成员和接口的类型参数, 在实例化 Box 时确定.
template <class T>
class Box {
    // class 中成员的默认访问权限为 private.
    T value_;

   public:
    explicit Box(const T& value) : value_(value) {}
    const T& get() const { return value_; }
};

int main() {
    // Box<int> 和 Box<std::string> 是同一模板生成的两种不同类型.
    // Box<int> 显式指定 T: int, 构造形参 const T&, 实参 int --> 绑定 const int&
    Box<int> number(7);
    // Box<std::string> 显式指定 T: std::string, 构造形参 const T&, 实参 const char[4]
    // --> 转换为临时 std::string, 绑定 const std::string&; 此处不推导 T.
    Box<std::string> text("cat");
    assert(number.get() == 7 && text.get() == "cat");
}

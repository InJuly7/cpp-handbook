/* demo-meta
{
  "id": "advanced.lambdas.bind_generic_callable",
  "learned": true,
  "title": "bind 保存具有模板调用运算符的对象",
  "standard": "c++11",
  "section": "lambdas",
  "kind": "language",
  "tags": [
    "lambdas",
    "bind_generic_callable"
  ],
  "knowledge_points": [
    "函数对象可提供模板 operator()",
    "bind 占位符将调用实参转发给函数对象",
    "同一个 bind 对象支持多种参数类型"
  ],
  "prerequisites": [
    "basic.10_templates.function_template",
    "advanced.lambdas.bind_placeholders"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/utility/functional/bind.html"
  ]
}
*/

#include <cassert>
#include <functional>
#include <string>

struct Twice {
    // operator() 是成员函数模板. 每次调用时, 编译器根据实参类型推导 T.
    template <class T>
    T operator()(const T& value) const {
        return value + value;
    }
};
int main() {
    // std::bind 的第一个实参 Twice{} 创建一个函数对象, 保存在 repeated 里.
    // 第二个实参 _1 把调用 repeated 时的第一个实参转发给这个对象的 operator().
    // Twice{}(_1)
    auto repeated = std::bind(Twice{}, std::placeholders::_1);
    // repeated(3) 相当于 Twice{}(3), T 为 int. 传入 1.5 时, T 为 double.
    // _1 分别取各次调用的第一个实参: 3, 1.5 或 std::string("go").
    assert(repeated(3) == 6);
    assert(repeated(1.5) == 3.0);
    // T 为 std::string 时, value + value 把两个 "go" 拼接成 "gogo".
    assert(repeated(std::string("go")) == "gogo");
}

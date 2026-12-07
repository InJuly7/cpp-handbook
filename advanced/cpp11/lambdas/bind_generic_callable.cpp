/* demo-meta
{
  "id": "advanced.lambdas.bind_generic_callable",
  "learned": false,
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
    template <class T>
    T operator()(const T& value) const {
        return value + value;
    }
};
int main() {
    // 占位符把调用实参交给模板 operator(), 同一个绑定对象可接受不同类型.
    // 将函数对象 Twice{} 和占位符 std::placeholders::_1 传给 std::bind, 用结果初始化 repeated.
    auto repeated = std::bind(Twice{}, std::placeholders::_1);
    assert(repeated(3) == 6);
    assert(repeated(1.5) == 3.0);
    assert(repeated(std::string("go")) == "gogo");
}

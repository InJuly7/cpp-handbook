/* demo-meta
{
  "id": "advanced.object_model.deleted_overloads",
  "learned": true,
  "title": "删除重载限制隐式转换",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "deleted_overloads"
  ],
  "knowledge_points": [
    "删除的函数仍参与重载决议",
    "精确匹配的删除重载阻止调用",
    "float 优先提升为 double",
    "表达式检测验证可调用边界"
  ],
  "prerequisites": [
    "advanced.object_model.deleted_functions",
    "advanced.metaprogramming.expression_sfinae"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/function.html"
  ]
}
*/

#include <cassert>
#include <type_traits>
#include <utility>

bool permitted(int value) { return value > 0; }
bool permitted(char) = delete;
bool permitted(bool) = delete;
// 删除重载仍参与选择;
// 将接收 char, bool, double 的 permitted 重载定义为删除函数;
bool permitted(double) = delete;
template <class T>
// T: int, permitted(int) 可调用, 返回类型为 std::true_type, 其 value 为 true.
// declval 未求值: 编译器会检查表达式是否合法,表达式是什么类型, 不会执行里面的调用
// 若 T: char, std::declval<char>() --> char&&, 重载 permitted(char) --> 不可调用 --> 兜底重载 返回 std::false_type
// 此处不能只写类型名 std::true_type, 逗号右侧需要表达式 std::true_type{}.
auto callable(int) -> decltype(permitted(std::declval<T>()), std::true_type{});
// callable 的兜底重载使用省略号形参 (...).
template <class>
// auto callable(...) -> decltype(std::false_type{}); 与下面声明等价
std::false_type callable(...);
int main() {
    static_assert(decltype(callable<int>(0))::value, "int accepted");
    static_assert(!decltype(callable<char>(0))::value, "char deleted");
    static_assert(!decltype(callable<bool>(0))::value, "bool deleted");
    static_assert(!decltype(callable<double>(0))::value, "double deleted");
    // float 提升为 double 比转成 int 更合适, 因而也被拒绝.
    static_assert(!decltype(callable<float>(0))::value, "float selects deleted double");
    assert(permitted(4));
}

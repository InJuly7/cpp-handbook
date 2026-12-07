/* demo-meta
{
  "id": "advanced.object_model.deleted_overloads",
  "learned": false,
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
// 删除重载仍参与选择; float 提升为 double 比转成 int 更合适, 因而也被拒绝.
// 将接收 double 的 permitted 重载定义为删除函数; 上方同样删除 char 和 bool 重载.
bool permitted(double) = delete;
template <class T>
auto callable(int) -> decltype(permitted(std::declval<T>()), std::true_type{});
template <class>
std::false_type callable(...);
int main() {
    static_assert(decltype(callable<int>(0))::value, "int accepted");
    static_assert(!decltype(callable<char>(0))::value, "char deleted");
    static_assert(!decltype(callable<bool>(0))::value, "bool deleted");
    static_assert(!decltype(callable<double>(0))::value, "double deleted");
    static_assert(!decltype(callable<float>(0))::value, "float selects deleted double");
    assert(permitted(4));
}

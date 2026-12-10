/* demo-meta
{
  "id": "advanced.type_system.type_aliases",
  "learned": true,
  "title": "using 与别名模板",
  "standard": "c++11",
  "section": "type_system",
  "kind": "language",
  "tags": [
    "type_system",
    "type_aliases"
  ],
  "knowledge_points": [
    "using 定义类型别名",
    " 别名模板接收类型参数",
    " 别名保持原类型身份"
  ],
  "prerequisites": [
    "basic.01_values.enum_typedef",
    "basic.10_templates.class_template",
    "advanced.metaprogramming.is_same"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/type_alias.html"
  ]
}
*/

#include <cassert>
#include <vector>
#include <type_traits>

// 用 using 将 Count 定义为 unsigned int 的类型别名.
using Count = unsigned int;

// 把类型别名 using 与 类型模板参数 T 结合使用
// 别名模板把 T 传给 vector; Sequence<int> 仍是 vector<int> 本身.
// 定义别名模板 Sequence, 将 Sequence<T> 命名为 std::vector<T>.
template <class T>
using Sequence = std::vector<T>;
int main() {
    // std::vector<int>
    Sequence<int> values(3, 7);
    // unsigned int
    Count count = 3;
    static_assert(std::is_same<Sequence<int>, std::vector<int>>::value, "same type");
    assert(values.size() == count && values[0] == 7);
}

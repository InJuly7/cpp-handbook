/* demo-meta
{
  "id": "advanced.type_system.factory_initialization_syntax",
  "learned": true,
  "title": "工厂模板中的初始化语法",
  "standard": "c++11",
  "section": "type_system",
  "kind": "language",
  "tags": [
    "type_system",
    "factory_initialization_syntax"
  ],
  "knowledge_points": [
    "圆括号构造 vector 的数量和值",
    "花括号构造 vector 的元素序列",
    "参数包转发保留两种接口语义"
  ],
  "prerequisites": [
    "advanced.metaprogramming.variadic_templates",
    "advanced.object_model.perfect_forwarding",
    "advanced.type_system.auto_deduction",
    "advanced.metaprogramming.pack_expansion",
    "advanced.type_system.list_initialization",
    "basic.14_containers.vector"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/list_initialization.html"
  ]
}
*/

#include <cassert>
#include <utility>
#include <vector>

template <class T, class... Args>
T with_parentheses(Args&&... args) {
    // 展开 std::forward<Args>(args), 用圆括号直接初始化返回的 T 对象.
    return T(std::forward<Args>(args)...);
}
template <class T, class... Args>
T with_braces(Args&&... args) {
    // 同一组实参改用花括号, vector 会优先解释成元素列表而非数量和值.
    // 展开相同模式, 用花括号直接列表初始化返回的 T 对象.
    return T{std::forward<Args>(args)...};
}
int main() {
    // 显示推导T: std::vector<int>
    // Args隐式推导为 int, args 声明类型是 int&&,
    // std::vector<int>(3,8)
    auto repeated = with_parentheses<std::vector<int>>(3, 8);
    // std::vector<int>{3,8}
    auto elements = with_braces<std::vector<int>>(3, 8);
    assert(repeated.size() == 3 && repeated[0] == 8 && repeated[2] == 8 && repeated[1] == 8);
    assert(elements.size() == 2 && elements[0] == 3 && elements[1] == 8);
}

/* demo-meta
{
  "id": "advanced.type_system.subscript_return_types",
  "learned": false,
  "title": "尾置返回类型保留下标结果",
  "standard": "c++11",
  "section": "type_system",
  "kind": "language",
  "tags": [
    "type_system",
    "subscript_return_types"
  ],
  "knowledge_points": [
    "decltype(c[i]) 保留引用结果",
    "const 容器产生 const 引用",
    "vector<bool> 下标返回代理对象"
  ],
  "prerequisites": [
    "advanced.type_system.trailing_return",
    "advanced.type_system.decltype",
    "advanced.type_system.proxy_snapshot",
    "advanced.metaprogramming.is_same"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/decltype.html"
  ]
}
*/

#include <cassert>
#include <cstddef>
#include <type_traits>
#include <vector>

template <class Container>
// 直接采用下标表达式的结果类型, 因而同时保留普通引用, const 引用或代理.
// 定义 element, 以 decltype(values[index]) 作为尾置返回类型.
auto element(Container& values, std::size_t index) -> decltype(values[index]) {
    return values[index];
}
int main() {
    std::vector<int> values{3, 5};
    const std::vector<int>& fixed = values;
    static_assert(std::is_same<decltype(element(values, 0)), int&>::value, "reference");
    static_assert(std::is_same<decltype(element(fixed, 0)), const int&>::value, "const reference");
    element(values, 1) = 8;
    std::vector<bool> flags{false};
    static_assert(std::is_same<decltype(element(flags, 0)), std::vector<bool>::reference>::value, "proxy");
    element(flags, 0) = true;
    assert(values[1] == 8 && flags[0]);
}

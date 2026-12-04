/* demo-meta
{
  "id": "advanced.metaprogramming.if_constexpr",
  "learned": false,
  "title": "if constexpr 编译期分支",
  "standard": "c++17",
  "section": "metaprogramming",
  "kind": "language",
  "tags": [
    "metaprogramming",
    "if_constexpr"
  ],
  "knowledge_points": [
    "根据类型条件选择分支",
    " 未选分支延后实例化",
    " 各类型形成有效接口"
  ],
  "prerequisites": [
    "advanced.metaprogramming.type_traits",
    "basic.13_strings.string_operations"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/if.html"
  ]
}
*/

#include <cassert>
#include <type_traits>
#include <string>

template <class T>
int count(const T& value) {
    // 按编译期条件选择分支; 对当前模板实例, 舍弃分支中的依赖代码无需实例化.
    if constexpr (std::is_integral<T>::value) {
        return static_cast<int>(value);
    } else {
        return static_cast<int>(value.size());
    }
}
int main() {
    assert(count(3) == 3);
    assert(count(std::string("hello")) == 5);
}

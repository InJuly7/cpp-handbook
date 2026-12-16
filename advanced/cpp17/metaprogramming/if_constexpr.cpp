/* demo-meta
{
  "id": "advanced.metaprogramming.if_constexpr",
  "learned": true,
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
    // 编译器根据 T 的类型选择分支,未选中的分支无需针对该类型生成具体代码;
    if constexpr (std::is_integral<T>::value) {
        return static_cast<int>(value);
    } else {
        // 虽然 int 没有 size(), 未选中的分支不会为 int 类型生成代码
        // 编译器不会报错
        return static_cast<int>(value.size());
    }
}
int main() {
    assert(count(3) == 3);
    // sizeof("hello") == 6
    // sizeof(std::string) 查询字符串对象自身的大小, 不表示其中保存的字符数.
    assert(count(std::string("hello")) == 5);
}

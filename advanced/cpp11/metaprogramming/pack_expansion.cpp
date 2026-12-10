/* demo-meta
{
  "id": "advanced.metaprogramming.pack_expansion",
  "learned": true,
  "title": "参数包展开",
  "standard": "c++11",
  "section": "metaprogramming",
  "kind": "language",
  "tags": [
    "metaprogramming",
    "pack_expansion"
  ],
  "knowledge_points": [
    "函数参数包",
    " 在初始化列表中展开表达式",
    " 展开结果构造标准数组"
  ],
  "prerequisites": [
    "advanced.metaprogramming.variadic_templates",
    "advanced.library.std_array"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/parameter_pack.html"
  ]
}
*/

#include <cassert>
#include <array>

// 类型模板参数包 Ts
template <class... Ts>
// values 是函数 doubled 的函数参数包
std::array<int, sizeof...(Ts)> doubled(Ts... values) {
    // ... 将前面的模式对每个实参展开一次, 空包生成零元素数组.
    // 在数组初始值列表中展开 (static_cast<int>(values) * 2) 模式.
    return {{(static_cast<int>(values) * 2)...}};
}
int main() {
    std::array<int, 3> values = doubled(1, 2, 3);
    assert(values[0] == 2 && values[2] == 6);
    std::array<int, 0> empty = doubled();
    assert(empty.empty());
}

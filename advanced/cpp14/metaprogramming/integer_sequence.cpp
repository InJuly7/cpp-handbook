/* demo-meta
{
  "id": "advanced.metaprogramming.integer_sequence",
  "learned": false,
  "title": "整数序列与索引展开",
  "standard": "c++14",
  "section": "metaprogramming",
  "kind": "language",
  "tags": [
    "metaprogramming",
    "integer_sequence"
  ],
  "knowledge_points": [
    "make_index_sequence 生成索引类型包",
    " index_sequence 接收索引",
    " 按索引展开 tuple 元素"
  ],
  "prerequisites": [
    "advanced.metaprogramming.pack_expansion",
    "advanced.library.std_tuple"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/utility/integer_sequence.html"
  ]
}
*/

#include <cassert>
#include <array>
#include <tuple>
#include <utility>

template <class Tuple, std::size_t... I>
std::array<int, sizeof...(I)> values(const Tuple& tuple, std::index_sequence<I...>) {
    return {{std::get<I>(tuple)...}};
}
int main() {
    auto tuple = std::make_tuple(2, 4, 6);
    // 生成 0, 1, 2 索引包, 再按索引展开每次 get<I> 调用.
    auto result = values(tuple, std::make_index_sequence<3>{});
    assert(result[0] == 2 && result[2] == 6);
}

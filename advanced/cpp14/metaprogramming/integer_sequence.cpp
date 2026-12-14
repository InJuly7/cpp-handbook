/* demo-meta
{
  "id": "advanced.metaprogramming.integer_sequence",
  "learned": true,
  "title": "整数序列与索引展开",
  "standard": "c++14",
  "section": "metaprogramming",
  "kind": "language",
  "tags": [
    "metaprogramming",
    "integer_sequence"
  ],
  "knowledge_points": [
    "make_index_sequence 生成索引序列类型",
    "从 index_sequence 推导非类型模板参数包",
    "按索引展开 tuple 元素"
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

// 回顾 doubled(1, 2, 3) 中的两种参数包:
// template <class... Ts> 声明类型模板参数包 Ts, 这里包含 int, int, int.
// doubled(Ts... values) 中的 values 是函数参数包, 分别接收 1, 2, 3.
//
// 这里 values 是函数名. std::size_t... I 声明非类型模板参数包 I, 包中存放索引值.
// std::index_sequence<I...> 是一个形参的类型. 用它匹配第二个实参的类型 std::index_sequence<0, 1, 2>,
// 推导出索引 0, 1, 2. sizeof...(I) 取索引个数 3, 用作数组长度.
template <class Tuple, std::size_t... I>
std::array<int, sizeof...(I)> values(const Tuple& tuple, std::index_sequence<I...>) {
    // std::tuple 没有 operator[]. 用 std::get<I>(tuple) 访问下标为 I 的元素.
    // tuple 各元素的类型可以不同, 所以索引 I 写在 <> 中作为非类型模板实参, 让编译器在编译期确定返回类型.
    // std::get<I>(tuple)... 展开为 std::get<0>(tuple), std::get<1>(tuple), std::get<2>(tuple).
    // 取出 2, 4, 6 初始化数组.
    return {{std::get<I>(tuple)...}};
}

int main() {
    auto tuple = std::make_tuple(2, 4, 6);
    // std::make_index_sequence<3> 是 std::index_sequence<0, 1, 2> 的别名.
    // 用 {} 创建这个类型的对象, 作为第二个实参传给 values.
    auto result = values(tuple, std::make_index_sequence<3>{});
    assert(result[0] == 2 && result[2] == 6);
}

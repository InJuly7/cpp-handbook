/* demo-meta
{
  "id": "advanced.constant_evaluation.constexpr_array_extent",
  "learned": true,
  "title": "编译期提取原生数组长度",
  "standard": "c++11",
  "section": "constant_evaluation",
  "kind": "language",
  "tags": [
    "constant_evaluation",
    "constexpr_array_extent"
  ],
  "knowledge_points": [
    "数组引用形参推导长度",
    "constexpr 结果用作 array 的模板实参",
    "noexcept 表达查询"
  ],
  "prerequisites": [
    "basic.10_templates.non_type_parameter",
    "advanced.library.std_array",
    "advanced.constant_evaluation.constexpr_function",
    "advanced.object_model.noexcept"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/template_argument_deduction.html"
  ]
}
*/

#include <cassert>
#include <array>
#include <cstddef>

template <class T, std::size_t N>
constexpr std::size_t extent(T (&)[N]) noexcept {
    return N;
}
int main() {
    int source[] = {2, 4, 6};
    // source 是 int[3] 数组. 调用 extent(source) 时, 左值引用形参 int (&)[3] 绑定到 source.
    // 只读取数组类型推导出的 N, constexpr 返回值可用作 array 的编译期长度.
    // 将 extent(source) 的常量结果作为 std::array 的元素数量模板实参, 定义 target.
    std::array<int, extent(source)> target{};
    static_assert(extent(source) == 3, "array extent");
    static_assert(noexcept(extent(source)), "query is nonthrowing");
    assert(target.size() == 3 && target[0] == 0);
}

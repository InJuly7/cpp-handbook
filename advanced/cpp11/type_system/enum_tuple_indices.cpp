/* demo-meta
{
  "id": "advanced.type_system.enum_tuple_indices",
  "learned": true,
  "title": "枚举值命名 tuple 索引",
  "standard": "c++11",
  "section": "type_system",
  "kind": "language",
  "tags": [
    "type_system",
    "enum_tuple_indices"
  ],
  "knowledge_points": [
    "非限域枚举隐式转为索引",
    "限域枚举通过 constexpr 转换",
    "underlying_type 提取底层类型",
    "转换结果用作 get 的模板实参"
  ],
  "prerequisites": [
    "advanced.type_system.scoped_enums",
    "advanced.library.std_tuple",
    "advanced.constant_evaluation.constexpr_function",
    "advanced.type_system.auto_deduction",
    "advanced.object_model.noexcept"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/enum.html"
  ]
}
*/

#include <cassert>
#include <string>
#include <tuple>
#include <type_traits>

enum LegacyField { label, count };
enum class Field { label, count };
template <class Enum>
constexpr typename std::underlying_type<Enum>::type index(Enum value) noexcept {
    return static_cast<typename std::underlying_type<Enum>::type>(value);
}
int main() {
    auto entry = std::make_tuple(std::string("green"), 9);
    // 非限域枚举的隐式转换
    assert(std::get<label>(entry) == "green");
    // Enum 推导为 Field
    static_assert(index(Field::count) == 1, "constant index");
    // 把限域枚举显式转换为底层整数, constexpr 结果可用作 get 的索引模板实参.
    // 将 index(Field::count) 用作 std::get 的索引模板实参, 从 entry 读取对应元素.
    assert(std::get<index(Field::count)>(entry) == 9);
}

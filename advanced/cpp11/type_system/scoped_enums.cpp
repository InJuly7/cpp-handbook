/* demo-meta
{
  "id": "advanced.type_system.scoped_enums",
  "learned": true,
  "title": "枚举类与底层类型",
  "standard": "c++11",
  "section": "type_system",
  "kind": "language",
  "tags": [
    "type_system",
    "scoped_enums"
  ],
  "knowledge_points": [
    "enum class 限定枚举名",
    " 显式选择底层整数类型",
    " 显式转换取得整数值"
  ],
  "prerequisites": [
    "basic.01_values.enum_typedef",
    "advanced.metaprogramming.type_traits"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/enum.html"
  ]
}
*/

#include <cassert>
#include <type_traits>

// 定义限域枚举 Color, 底层类型为 unsigned int, 枚举项为 red 和 green.
enum class Color : unsigned int { red = 1, green = 2 };
int main() {
    // 用限定名 Color::green 初始化 Color 对象 color.
    Color color = Color::green;
    // 取枚举 Color 的底层整数类型
    static_assert(std::is_same<std::underlying_type<Color>::type, unsigned int>::value, "underlying type");
    assert(static_cast<unsigned int>(color) == 2u);
}

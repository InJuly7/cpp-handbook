/* demo-meta
{
  "id": "advanced.type_system.enum_forward_declarations",
  "learned": true,
  "title": "枚举前置声明与底层类型",
  "standard": "c++11",
  "section": "type_system",
  "kind": "language",
  "tags": [
    "type_system",
    "enum_forward_declarations"
  ],
  "knowledge_points": [
    "限域枚举默认底层类型为 int",
    "固定底层类型的普通枚举可前置声明",
    "枚举名保持在各自作用域",
    "底层类型通过 underlying_type 查询"
  ],
  "prerequisites": [
    "advanced.type_system.scoped_enums",
    "advanced.metaprogramming.type_traits"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/enum.html"
  ]
}
*/

#include <cassert>
#include <type_traits>

// 限域枚举默认底层类型为 int, 普通枚举前置声明则需要明确底层类型.
// 前置声明限域枚举 Mode.
enum class Mode;
// 前置声明底层类型为 unsigned int 的非限域枚举 State
enum State : unsigned int;
struct Record {
    Mode mode;
    State state;
};
enum class Mode { idle, active };
enum State : unsigned int { pending, ready };
int main() {
    int idle = 4;
    Record record{Mode::idle, ready};
    // 用 std::underlying_type<Mode>::type 取得 Mode 的底层类型.
    static_assert(std::is_same<std::underlying_type<Mode>::type, int>::value, "default underlying type");
    static_assert(std::is_same<std::underlying_type<State>::type, unsigned int>::value, "fixed underlying type");
    // 编辑时确定能否i进行隐式类型转换
    // 限域 enum 不能隐式转化为 int
    static_assert(!std::is_convertible<Mode, int>::value, "scoped boundary");
    // 非限域枚举/普通枚举可以进行隐式转换为底层类型
    static_assert(std::is_convertible<State, unsigned int>::value, "unscoped conversion");
    assert(idle == 4 && record.mode == Mode::idle && record.state == ready);
}

/* demo-meta
{
  "id": "advanced.control_flow.switch_init",
  "learned": true,
  "title": "switch 初始化语句与枚举类条件",
  "standard": "c++17",
  "section": "control_flow",
  "kind": "language",
  "tags": [
    "control_flow",
    "switch",
    "init_statement"
  ],
  "knowledge_points": [
    "初始化语句与条件由分号分隔",
    "auto 推导初始化变量类型",
    "enum class 无需转 int 即可分派",
    "初始化变量的 switch 作用域"
  ],
  "prerequisites": [
    "basic.03_control_flow.switch",
    "advanced.type_system.auto_deduction",
    "advanced.type_system.scoped_enums",
    "basic.05_arrays.c_string"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/switch.html"
  ]
}
*/

#include <cassert>

enum class State { stopped, running };

int main() {
    State state = State::stopped;
    int result = 0;
    // C++17: 分号前初始化, 分号后才是分派条件, switch (初始化语句; 判断条件)
    // enum class 可以直接用于 switch, 不需要 static_cast<int>.
    switch (auto s = State::running; state) {
        case State::stopped:
            // 条件使用外层 state, 初始化变量 s 在 switch 内仍可访问.
            assert(s == State::running);
            result = 1;
            break;
        case State::running:
            assert(state == State::running);
            result = 2;
            break;
    }
    assert(result == 1);
    // 内层 s 已离开作用域, 外层 state 保持原值.
    assert(state == State::stopped);

    // 初始化变量不必是整数或枚举, 只要分号后的条件符合要求.
    const char* text = "outer";
    switch (auto text = "add"; text[0]) {
        case 'a':
            assert(text[1] == 'd');
            result = 3;
            break;
        default:
            result = 0;
            break;
    }
    assert(result == 3);
    assert(text[0] == 'o');
}

/* demo-meta
{
  "id": "basic.03_control_flow.switch",
  "learned": true,
  "title": "switch 条件类型与分支作用域",
  "standard": "c++98",
  "section": "03_control_flow",
  "kind": "language",
  "tags": [
    "control_flow",
    "switch"
  ],
  "prerequisites": [
    "basic.01_values.variables",
    "basic.01_values.enum_typedef",
    "basic.01_values.scope",
    "basic.01_values.constants"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/switch.html"
  ],
  "knowledge_points": [
    "整数, 字符与枚举条件",
    "多个 case 共用分支",
    "break, default 与无匹配分支",
    "条件中的变量声明",
    "case 常量与分支块作用域"
  ]
}
*/

#include <cassert>

int main() {
    int day = 2;
    int hours = 0;
    // 用 day 作为 switch 条件, 用 case 和 default 标签标记分支入口.
    switch (day) {
        // case 是入口标签, 不会自动结束分支.
        case 1:
        case 2:
            hours = 8;
            break;
        default:
            hours = 0;
            break;
    }
    assert(hours == 8);

    // 在 switch 条件中定义 int 变量 day, 用 7 初始化它.
    // 条件中声明变量从 C++98 就可用; day 的作用域止于此 switch.
    switch (int day = 7) {
        case 1:
        case 2:
            hours = 8;
            break;
        default:
            // default 接收所有未匹配值, 仍能访问条件中声明的 day.
            assert(day == 7);
            hours = 0;
            break;
    }
    assert(hours == 0);
    assert(day == 2);

    // char 是整数类型, 可以直接匹配字符常量.
    char command = 'a';
    int count = 3;
    switch (command) {
        case 'a': {
            // case 本身不创建作用域. 用 {} 包住局部变量的初始化,
            // 避免跳到其他 case 时跨过初始化.
            int delta = 2;
            count += delta;
            break;
        }
        case 'r': {
            int delta = 1;
            count -= delta;
            break;
        }
        default:
            break;
    }
    assert(count == 5);

    // 无作用域枚举也可直接作为条件.
    enum State { stopped, running };
    State state = running;
    bool active = false;
    switch (state) {
        case stopped:
            active = false;
            break;
        case running:
            active = true;
            break;
    }
    assert(active);

    const int accepted = 1;
    int code = 9;
    int result = 42;
    switch (code) {
        // case 必须是整型常量表达式; 不能使用普通运行期变量或范围.
        case accepted:
            result = 0;
            break;
    }
    // 没有匹配项且没有 default 时, 整个 switch 主体不执行.
    assert(result == 42);
    /*
     * 错误用法, 不执行:
     * switch 条件必须是整型, 枚举或可转换为这些类型的类对象, double 和字符串不符合要求.
     * GCC 14 诊断示例:
     * switch quantity not an integer
     * switch (1.5) {}
     * switch ("start") {}
     */
}

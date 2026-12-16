/* demo-meta
{
  "id": "advanced.attributes.fallthrough",
  "learned": true,
  "title": "fallthrough 标记有意贯穿",
  "standard": "c++17",
  "section": "attributes",
  "kind": "language",
  "tags": [
    "attributes",
    "switch",
    "fallthrough"
  ],
  "knowledge_points": [
    "带分号的 fallthrough 空语句",
    "贯穿执行后续 case 而不重新匹配",
    "break 结束贯穿路径"
  ],
  "prerequisites": [
    "basic.03_control_flow.switch",
    "basic.04_functions.value_parameters"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/attributes/fallthrough.html"
  ]
}
*/

#include <cassert>

int steps_for(int stage) {
    int steps = 0;
    switch (stage) {
        case 1:
            steps += 1;
            // 属性说明这里有意不写 break; 不改变原有控制流.
            // [[fallthrough]]; 后必须接本 switch 的 case 或 default 标签.
            // 后面不能再插入其他可执行语句
            [[fallthrough]];
        case 2:
            // 即使 stage 是 1, 也继续执行这里, 不再比较是否等于 2.
            steps += 2;
            break;
        default:
            steps = -1;
            break;
    }
    return steps;
}

int main() {
    int from_first = steps_for(1);
    int from_second = steps_for(2);
    int unmatched = steps_for(9);
    assert(from_first == 3);
    assert(from_second == 2);
    assert(unmatched == -1);
}

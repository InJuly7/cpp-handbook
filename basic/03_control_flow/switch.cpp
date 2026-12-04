/* demo-meta
{
  "id": "basic.03_control_flow.switch",
  "learned": false,
  "title": "switch 与 break",
  "standard": "c++98",
  "section": "03_control_flow",
  "kind": "language",
  "tags": [
    "control_flow",
    "switch"
  ],
  "prerequisites": [
    "basic.01_values.variables"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/switch.html"
  ],
  "knowledge_points": [
    "整数条件分派",
    "多个 case 共用分支",
    "break 与 default"
  ]
}
*/

#include <cassert>

int main() {
    int day = 2;
    int hours = 0;
    switch (day) {
        // case 1 和 case 2 共用下面的分支; break 结束 switch.
        case 1:
        case 2:
            hours = 8;
            break;
        // default 接收前面 case 都未匹配的值.
        default:
            hours = 0;
            break;
    }
    assert(hours == 8);
}

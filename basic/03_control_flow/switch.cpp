/* demo-meta
{
  "id": "basic.03_control_flow.switch",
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
    case 1:
    case 2:
        hours = 8;
        break;
    default:
        hours = 0;
        break;
    }
    assert(hours == 8);
}

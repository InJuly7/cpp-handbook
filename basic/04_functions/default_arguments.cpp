/* demo-meta
{
  "id": "basic.04_functions.default_arguments",
  "learned": true,
  "title": "默认实参",
  "standard": "c++98",
  "section": "04_functions",
  "kind": "language",
  "tags": [
    "functions",
    "default_arguments"
  ],
  "prerequisites": [
    "basic.04_functions.value_parameters"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/default_arguments.html"
  ],
  "knowledge_points": [
    "形参默认值",
    "省略尾部实参",
    "显式实参覆盖默认值"
  ]
}
*/

#include <cassert>

// 为形参 height 指定默认实参 2.
// 调用者省略尾部实参时, 会使用对应形参的默认实参; 显式传入的实参优先.
int rectangle_area(int width, int height = 2) { return width * height; }

int main() {
    assert(rectangle_area(3) == 6);
    assert(rectangle_area(3, 4) == 12);
}

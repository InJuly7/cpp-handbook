/* demo-meta
{
  "id": "basic.07_classes.struct",
  "title": "结构体聚合初始化",
  "standard": "c++98",
  "section": "07_classes",
  "kind": "language",
  "tags": [
    "classes",
    "struct"
  ],
  "prerequisites": [
    "basic.04_functions.value_parameters"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/aggregate_initialization.html"
  ]
}
*/

#include <cassert>

struct Point {
    int x;
    int y;
};

int main() {
    Point p = {2, 3};
    p.x += 4;
    assert(p.x == 6 && p.y == 3);
    Point origin = {0, 0};
    assert(origin.x == 0 && origin.y == 0);
}

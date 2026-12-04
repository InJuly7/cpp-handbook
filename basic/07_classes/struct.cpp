/* demo-meta
{
  "id": "basic.07_classes.struct",
  "learned": true,
  "title": "结构体聚合初始化",
  "standard": "c++98",
  "section": "07_classes",
  "kind": "language",
  "tags": [
    "classes",
    "struct"
  ],
  "prerequisites": [
    "basic.01_values.variables"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/aggregate_initialization.html"
  ],
  "knowledge_points": [
    "struct 数据成员",
    "聚合初始化",
    "通过成员访问表达式修改数据"
  ]
}
*/

#include <cassert>

// 定义结构体 Point, 声明两个 int 数据成员 x 和 y.
struct Point {
    int x;
    int y;
};

int main() {
    // 聚合初始化按成员声明顺序给 x, y 赋初值.
    // 定义 Point 对象 p, 用 {2, 3} 对它进行聚合初始化.
    Point p = {2, 3};
    // 通过 对象.成员 访问和修改当前对象的数据.
    p.x += 4;
    assert(p.x == 6 && p.y == 3);
    Point origin = {0, 0};
    assert(origin.x == 0 && origin.y == 0);
}

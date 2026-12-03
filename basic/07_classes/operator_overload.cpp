/* demo-meta
{
  "id": "basic.07_classes.operator_overload",
  "title": "运算符重载",
  "standard": "c++98",
  "section": "07_classes",
  "kind": "language",
  "tags": [
    "classes",
    "operator_overload"
  ],
  "prerequisites": [
    "basic.07_classes.struct",
    "basic.04_functions.reference_parameters",
    "basic.02_operators.comparison"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/operators.html"
  ],
  "knowledge_points": [
    "非成员 operator+",
    "operator==",
    "自定义类型的值运算"
  ]
}
*/

#include <cassert>

struct Point {
    int x;
    int y;
};
Point operator+(const Point& a, const Point& b) {
    Point sum = {a.x + b.x, a.y + b.y};
    return sum;
}
bool operator==(const Point& a, const Point& b) {
    return a.x == b.x && a.y == b.y;
}

int main() {
    Point a = {1, 2};
    Point b = {3, 4};
    Point expected = {4, 6};
    assert(a + b == expected);
}

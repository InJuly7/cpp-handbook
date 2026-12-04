/* demo-meta
{
  "id": "basic.07_classes.operator_overload",
  "learned": false,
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
// 定义非成员加法运算符重载 operator+, 两个形参为 const Point 左值引用, 返回 Point.
// operator+ 定义两个 Point 相加的含义, 返回逐成员相加的新值.
// 形参 a, b 都是 const Point 类型的左值引用, 绑定到参与相加的实参对象.
// Point 由 struct 定义, 也是类类型; 不能通过这些引用修改所绑定的对象.
Point operator+(const Point& a, const Point& b) {
    Point sum = {a.x + b.x, a.y + b.y};
    return sum;
}
// 定义非成员相等运算符重载 operator==, 返回类型为 bool.
// operator== 定义 Point 的相等条件: 两个坐标分别相等.
// 形参 a, b 同样通过引用绑定到参与比较的 Point 对象.
bool operator==(const Point& a, const Point& b) { return a.x == b.x && a.y == b.y; }

int main() {
    Point a = {1, 2};
    Point b = {3, 4};
    Point expected = {4, 6};
    assert(a + b == expected);
}

/* demo-meta
{
  "id": "basic.12_organization.namespaces",
  "learned": false,
  "title": "命名空间与别名",
  "standard": "c++98",
  "section": "12_organization",
  "kind": "language",
  "tags": [
    "organization",
    "namespaces"
  ],
  "prerequisites": [
    "basic.04_functions.value_parameters"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/namespace.html"
  ],
  "knowledge_points": [
    "命名空间定义",
    "限定名字访问",
    "namespace 别名",
    "using 声明"
  ]
}
*/

#include <cassert>

// 定义命名空间 geometry, 在其中定义函数 area.
namespace geometry {
int area(int side) { return side * side; }
}  // namespace geometry
// 将 geo 定义为 geometry 的命名空间别名.
// 命名空间别名缩短限定名, geo::area 与 geometry::area 指向同一函数.
namespace geo = geometry;

int main() {
    // using 声明把这个函数名引入当前作用域.
    using geometry::area;
    assert(area(3) == 9);
    assert(geo::area(4) == 16);
}

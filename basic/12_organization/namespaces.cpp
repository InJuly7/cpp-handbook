/* demo-meta
{
  "id": "basic.12_organization.namespaces",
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
  ]
}
*/

#include <cassert>

namespace geometry {
int area(int side) { return side * side; }
}
namespace geo = geometry;

int main() {
    using geometry::area;
    assert(area(3) == 9);
    assert(geo::area(4) == 16);
}

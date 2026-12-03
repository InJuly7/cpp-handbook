/* demo-meta
{
  "id": "basic.16_utilities.math",
  "title": "cmath 与浮点误差容限",
  "standard": "c++98",
  "section": "16_utilities",
  "kind": "library",
  "tags": [
    "utilities",
    "math"
  ],
  "prerequisites": [
    "basic.01_values.fundamental_types"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/numeric/math.html"
  ]
}
*/

#include <cassert>
#include <cmath>

int main() {
    double root = std::sqrt(2.0);
    assert(std::fabs(root * root - 2.0) < 1e-12);
    assert(std::floor(2.75) == 2.0);
    assert(std::ceil(2.25) == 3.0);
    assert(std::fabs(-3.0) == 3.0);
}

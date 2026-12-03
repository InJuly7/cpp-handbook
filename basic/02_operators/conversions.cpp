/* demo-meta
{
  "id": "basic.02_operators.conversions",
  "title": "数值转换与 static_cast",
  "standard": "c++98",
  "section": "02_operators",
  "kind": "language",
  "tags": [
    "operators",
    "conversions"
  ],
  "prerequisites": [
    "basic.01_values.fundamental_types"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/static_cast.html"
  ]
}
*/

#include <cassert>

int main() {
    int count = 3;
    double promoted = count;
    double ratio = static_cast<double>(count) / 2;
    int truncated = static_cast<int>(3.75);
    assert(promoted == 3.0);
    assert(ratio == 1.5);
    assert(truncated == 3);
}

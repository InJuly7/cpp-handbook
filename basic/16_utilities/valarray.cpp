/* demo-meta
{
  "id": "basic.16_utilities.valarray",
  "title": "valarray 逐元素运算",
  "standard": "c++98",
  "section": "16_utilities",
  "kind": "library",
  "tags": [
    "utilities",
    "valarray"
  ],
  "prerequisites": [
    "basic.01_values.fundamental_types"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/numeric/valarray.html"
  ]
}
*/

#include <cassert>
#include <valarray>

int main() {
    int data[] = {1, 2, 3};
    std::valarray<int> values(data, 3);
    std::valarray<int> doubled = values * 2;
    assert(doubled[0] == 2 && doubled[2] == 6);
    assert(doubled.sum() == 12);
}

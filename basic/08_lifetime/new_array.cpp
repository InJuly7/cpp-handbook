/* demo-meta
{
  "id": "basic.08_lifetime.new_array",
  "title": "动态数组与 delete[]",
  "standard": "c++03",
  "section": "08_lifetime",
  "kind": "language",
  "tags": [
    "lifetime",
    "new_array"
  ],
  "prerequisites": [
    "basic.07_classes.constructor"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/delete.html"
  ]
}
*/

#include <cassert>

int main() {
    int* values = new int[3]();
    assert(values[0] == 0 && values[2] == 0);
    values[1] = 8;
    assert(values[1] == 8);
    delete[] values;
}

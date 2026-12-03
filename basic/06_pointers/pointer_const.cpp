/* demo-meta
{
  "id": "basic.06_pointers.pointer_const",
  "title": "指针与 const",
  "standard": "c++98",
  "section": "06_pointers",
  "kind": "language",
  "tags": [
    "pointers",
    "pointer_const"
  ],
  "prerequisites": [
    "basic.01_values.variables"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/pointer.html"
  ]
}
*/

#include <cassert>

int main() {
    int first = 3;
    int second = 5;
    const int* view = &first;
    view = &second;
    assert(*view == 5);
    int* const fixed = &first;
    *fixed = 7;
    assert(first == 7);
    const int* const frozen = &second;
    assert(*frozen == 5);
}

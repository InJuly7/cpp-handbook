/* demo-meta
{
  "id": "basic.06_pointers.pointer_arithmetic",
  "title": "数组内指针运算",
  "standard": "c++98",
  "section": "06_pointers",
  "kind": "language",
  "tags": [
    "pointers",
    "pointer_arithmetic"
  ],
  "prerequisites": [
    "basic.01_values.variables"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/operator_arithmetic.html"
  ]
}
*/

#include <cassert>

int main() {
    int values[] = {2, 4, 6};
    int* begin = values;
    int* end = values + 3;
    assert(end - begin == 3);
    assert(*(begin + 1) == 4);
    int sum = 0;
    for (int* p = begin; p != end; ++p) {
        sum += *p;
    }
    assert(sum == 12);
    // end 只用于边界比较.
}

/* demo-meta
{
  "id": "basic.04_functions.recursion",
  "title": "递归与终止条件",
  "standard": "c++98",
  "section": "04_functions",
  "kind": "language",
  "tags": [
    "functions",
    "recursion"
  ],
  "prerequisites": [
    "basic.01_values.variables"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/functions.html"
  ]
}
*/

#include <cassert>

unsigned int factorial(unsigned int n) {
    if (n < 2) {
        return 1;
    }
    return n * factorial(n - 1);
}

int main() {
    assert(factorial(0) == 1);
    assert(factorial(5) == 120);
}

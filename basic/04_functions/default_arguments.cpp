/* demo-meta
{
  "id": "basic.04_functions.default_arguments",
  "title": "默认实参",
  "standard": "c++98",
  "section": "04_functions",
  "kind": "language",
  "tags": [
    "functions",
    "default_arguments"
  ],
  "prerequisites": [
    "basic.01_values.variables"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/default_arguments.html"
  ]
}
*/

#include <cassert>

int rectangle_area(int width, int height = 2) {
    return width * height;
}

int main() {
    assert(rectangle_area(3) == 6);
    assert(rectangle_area(3, 4) == 12);
}

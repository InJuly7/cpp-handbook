/* demo-meta
{
  "id": "basic.05_arrays.array_parameter",
  "title": "数组参数与显式长度",
  "standard": "c++98",
  "section": "05_arrays",
  "kind": "language",
  "tags": [
    "arrays",
    "array_parameter"
  ],
  "prerequisites": [
    "basic.03_control_flow.for_loop"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/array.html"
  ]
}
*/

#include <cassert>
#include <cstddef>

int sum(const int* values, std::size_t count) {
    int result = 0;
    for (std::size_t i = 0; i < count; ++i) {
        result += values[i];
    }
    return result;
}

int main() {
    int values[] = {1, 3, 5};
    int result = sum(values, 3);
    assert(result == 9);
}

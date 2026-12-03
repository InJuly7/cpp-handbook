/* demo-meta
{
  "id": "basic.15_algorithms.functor_transform",
  "title": "函数对象与 transform",
  "standard": "c++98",
  "section": "15_algorithms",
  "kind": "library",
  "tags": [
    "algorithms",
    "functor_transform"
  ],
  "prerequisites": [
    "basic.14_containers.vector"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/algorithm/transform.html"
  ]
}
*/

#include <cassert>
#include <algorithm>

struct Multiply {
    int factor;
    explicit Multiply(int value) : factor(value) {}
    int operator()(int value) const { return value * factor; }
};

int main() {
    int values[] = {1, 2, 3};
    int result[3] = {0, 0, 0};
    std::transform(values, values + 3, result, Multiply(3));
    assert(result[0] == 3 && result[2] == 9);
}

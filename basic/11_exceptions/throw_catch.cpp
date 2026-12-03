/* demo-meta
{
  "id": "basic.11_exceptions.throw_catch",
  "title": "抛出与捕获异常",
  "standard": "c++98",
  "section": "11_exceptions",
  "kind": "language",
  "tags": [
    "exceptions",
    "throw_catch"
  ],
  "prerequisites": [
    "basic.04_functions.value_parameters"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/throw.html"
  ]
}
*/

#include <cassert>
#include <stdexcept>
#include <string>

int divide(int a, int b) {
    if (b == 0) {
        throw std::invalid_argument("zero divisor");
    }
    return a / b;
}

int main() {
    assert(divide(8, 2) == 4);
    bool caught = false;
    try {
        divide(8, 0);
    } catch (const std::invalid_argument& error) {
        caught = std::string(error.what()) == "zero divisor";
    }
    assert(caught);
}

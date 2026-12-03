/* demo-meta
{
  "id": "basic.11_exceptions.rethrow",
  "title": "重抛保留原异常",
  "standard": "c++98",
  "section": "11_exceptions",
  "kind": "language",
  "tags": [
    "exceptions",
    "rethrow"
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
#include <exception>
#include <stdexcept>
#include <string>

void forward_error() {
    try {
        throw std::runtime_error("failed");
    } catch (const std::exception&) {
        throw;
    }
}

int main() {
    bool caught = false;
    try {
        forward_error();
    } catch (const std::runtime_error& error) {
        caught = std::string(error.what()) == "failed";
    }
    assert(caught);
}

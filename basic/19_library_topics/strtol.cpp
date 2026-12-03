/* demo-meta
{
  "id": "basic.19_library_topics.strtol",
  "title": "strtol 转换与结束位置",
  "standard": "c++98",
  "section": "19_library_topics",
  "kind": "library",
  "tags": [
    "library_topics",
    "strtol"
  ],
  "prerequisites": [
    "basic.06_pointers.address_dereference"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/string/byte/strtol.html"
  ]
}
*/

#include <cassert>
#include <cstdlib>
#include <cerrno>

int main() {
    const char text[] = "123rest";
    char* end = 0;
    errno = 0;
    long value = std::strtol(text, &end, 10);
    assert(errno == 0 && value == 123);
    assert(end == text + 3 && *end == 'r');
    const char invalid[] = "none";
    value = std::strtol(invalid, &end, 10);
    assert(value == 0 && end == invalid);
}

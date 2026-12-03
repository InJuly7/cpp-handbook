/* demo-meta
{
  "id": "basic.13_strings.cstring_operations",
  "title": "C 字符串复制与连接",
  "standard": "c++98",
  "section": "13_strings",
  "kind": "library",
  "tags": [
    "strings",
    "cstring_operations"
  ],
  "prerequisites": [
    "basic.05_arrays.c_string"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/string/byte.html"
  ]
}
*/

#include <cassert>
#include <cstring>

int main() {
    char buffer[16] = "cat";
    std::strcat(buffer, "s");
    assert(std::strcmp(buffer, "cats") == 0);
    char copy[16];
    std::strcpy(copy, buffer);
    assert(std::strlen(copy) == 4);
    assert(std::strchr(copy, 't') == copy + 2);
    // 目标数组为终止符和全部字符预留空间.
}

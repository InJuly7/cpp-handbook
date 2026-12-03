/* demo-meta
{
  "id": "basic.05_arrays.c_string",
  "title": "字符数组与终止符",
  "standard": "c++98",
  "section": "05_arrays",
  "kind": "library",
  "tags": [
    "arrays",
    "c_string"
  ],
  "prerequisites": [
    "basic.03_control_flow.for_loop"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/string/byte/strlen.html"
  ]
}
*/

#include <cassert>
#include <cstring>

int main() {
    char text[] = "cat";
    assert(sizeof(text) == 4);
    assert(std::strlen(text) == 3);
    assert(text[3] == '\0');
    text[0] = 'b';
    assert(std::strcmp(text, "bat") == 0);
}

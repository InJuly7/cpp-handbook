/* demo-meta
{
  "id": "basic.19_library_topics.character_classification",
  "title": "字符分类与 unsigned char",
  "standard": "c++98",
  "section": "19_library_topics",
  "kind": "library",
  "tags": [
    "library_topics",
    "character_classification"
  ],
  "prerequisites": [
    "basic.06_pointers.address_dereference"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/string/byte/isalpha.html"
  ]
}
*/

#include <cassert>
#include <cctype>

int main() {
    const unsigned char digit = static_cast<unsigned char>('7');
    assert(std::isdigit(digit) != 0);
    const unsigned char letter = static_cast<unsigned char>('A');
    assert(std::isalpha(letter) != 0);
    assert(std::tolower(letter) == 'a');
    // cctype 接受 EOF 或可表示为 unsigned char 的值.
}

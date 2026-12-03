/* demo-meta
{
  "id": "basic.19_library_topics.locale",
  "title": "locale facet 字符分类",
  "standard": "c++98",
  "section": "19_library_topics",
  "kind": "library",
  "tags": [
    "library_topics",
    "locale"
  ],
  "prerequisites": [
    "basic.06_pointers.address_dereference"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/locale/ctype.html"
  ]
}
*/

#include <cassert>
#include <locale>

int main() {
    const std::locale locale = std::locale::classic();
    const std::ctype<char>& facet = std::use_facet<std::ctype<char> >(locale);
    assert(facet.is(std::ctype_base::alpha, 'A'));
    assert(facet.tolower('A') == 'a');
    assert(facet.toupper('b') == 'B');
}

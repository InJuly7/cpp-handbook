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
    "basic.19_library_topics.character_classification",
    "basic.04_functions.const_reference"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/locale/ctype.html"
  ],
  "knowledge_points": [
    "classic locale",
    "use_facet 取得 ctype",
    "字符分类",
    "字母大小写转换"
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

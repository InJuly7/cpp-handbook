/* demo-meta
{
  "id": "basic.19_library_topics.locale",
  "learned": true,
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
    // 定义 const locale 对象 locale, 用 std::locale::classic() 返回的经典区域设置初始化它.
    const std::locale locale = std::locale::classic();
    // 从指定 locale 取得字符分类规则 facet, 分类和大小写转换都使用其规则.
    const std::ctype<char>& facet = std::use_facet<std::ctype<char> >(locale);
    assert(facet.is(std::ctype_base::alpha, 'A'));
    assert(facet.tolower('A') == 'a');
    assert(facet.toupper('b') == 'B');
}

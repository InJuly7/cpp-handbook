/* demo-meta
{
  "id": "basic.19_library_topics.character_classification",
  "learned": false,
  "title": "字符分类与 unsigned char",
  "standard": "c++98",
  "section": "19_library_topics",
  "kind": "library",
  "tags": [
    "library_topics",
    "character_classification"
  ],
  "prerequisites": [
    "basic.01_values.fundamental_types",
    "basic.02_operators.conversions"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/string/byte/isalpha.html"
  ],
  "knowledge_points": [
    "isdigit 与 isalpha",
    "tolower",
    "unsigned char 转换确保合法输入范围"
  ]
}
*/

#include <cassert>
#include <cctype>

int main() {
    const unsigned char digit = static_cast<unsigned char>('7');
    // 调用 std::isdigit 对 digit 作数字字符分类, 将返回值与 0 比较.
    assert(std::isdigit(digit) != 0);
    const unsigned char letter = static_cast<unsigned char>('A');
    assert(std::isalpha(letter) != 0);
    assert(std::tolower(letter) == 'a');
    // cctype 接受 EOF 或可表示为 unsigned char 的值.
}

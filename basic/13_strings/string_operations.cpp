/* demo-meta
{
  "id": "basic.13_strings.string_operations",
  "learned": true,
  "title": "string 构造访问与拼接",
  "standard": "c++98",
  "section": "13_strings",
  "kind": "library",
  "tags": [
    "strings",
    "string_operations"
  ],
  "prerequisites": [
    "basic.05_arrays.c_string"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/string/basic_string.html"
  ],
  "knowledge_points": [
    "std::string 构造",
    "字符串拼接",
    "size 与 empty",
    "下标读写",
    "重复字符构造"
  ]
}
*/

#include <cassert>
#include <string>

int main() {
    // 定义 std::string 对象 text, 用 "cat" 直接初始化它, 调用字符串构造函数.
    std::string text("cat");
    // += 把字符序列追加到末尾, string 自动管理长度和存储.
    text += "s";
    assert(text.size() == 4 && text[0] == 'c');
    text[0] = 'b';
    assert(text == "bats");
    // 数量加字符的构造形式, 生成连续 3 个 x.
    std::string repeated(3, 'x');
    assert(repeated == "xxx");
    assert(!text.empty());
}

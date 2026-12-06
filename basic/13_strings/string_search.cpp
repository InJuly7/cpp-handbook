/* demo-meta
{
  "id": "basic.13_strings.string_search",
  "learned": true,
  "title": "string 查找与子串",
  "standard": "c++98",
  "section": "13_strings",
  "kind": "library",
  "tags": [
    "strings",
    "string_search"
  ],
  "prerequisites": [
    "basic.13_strings.string_operations"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/string/basic_string.html"
  ],
  "knowledge_points": [
    "find 与 npos",
    "substr 截取",
    "replace 替换",
    "erase 删除"
  ]
}
*/

#include <cassert>
#include <string>

int main() {
    std::string text("one,two,three");
    // 调用 text.find, 传入字符字面量逗号, 用返回值初始化 size_type 变量 comma.
    // find 返回首个匹配位置
    std::string::size_type comma = text.find(',');
    // 找不到时返回 string::npos.
    assert(text.find("four") == std::string::npos);
    assert(comma == 3);
    assert(text[comma] == ',');
    // substr 的前两个参数指定起点和子串长度
    std::string first = text.substr(0, 3);
    assert(first.length() == 3);
    assert(first == "one");

    // replace 的前两个参数指定起点和替换长度;
    text.replace(0, 3, "S");
    assert(text == "S,two,three");
    // erase(1) 删除下标 1 起的后缀.
    text.erase(1);
    assert(text == "S");
}

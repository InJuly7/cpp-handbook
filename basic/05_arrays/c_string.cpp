/* demo-meta
{
  "id": "basic.05_arrays.c_string",
  "learned": true,
  "title": "字符数组与终止符",
  "standard": "c++98",
  "section": "05_arrays",
  "kind": "library",
  "tags": [
    "arrays",
    "c_string"
  ],
  "prerequisites": [
    "basic.05_arrays.array",
    "basic.01_values.literals"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/string/byte/strlen.html"
  ],
  "knowledge_points": [
    "可修改字符数组",
    "末尾零字符",
    "strlen 与 sizeof",
    "strcmp 比较内容"
  ]
}
*/

#include <cassert>
#include <cstring>

int main() {
    // 定义字符数组 text, 用字符串字面量 "cat" 初始化它, 由初始值确定数组长度.
    char text[] = "cat";
    // 数组大小包含末尾 \0, strlen 只统计它之前的字符.
    assert(sizeof(text) == 4);
    assert(std::strlen(text) == 3);
    assert(text[3] == '\0');
    text[0] = 'b';
    // strcmp 按字符内容比较, 返回 0 表示内容相等.
    assert(std::strcmp(text, "bat") == 0);
}

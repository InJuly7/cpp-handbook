/* demo-meta
{
  "id": "basic.12_organization.include_guards",
  "learned": true,
  "title": "包含保护的条件编译机制",
  "standard": "c++98",
  "section": "12_organization",
  "kind": "language",
  "tags": [
    "organization",
    "include_guards"
  ],
  "knowledge_points": [
    "ifndef 查询保护宏",
    "define 标记已处理的声明",
    "重复处理同一保护块时保留一次定义"
  ],
  "prerequisites": [
    "basic.12_organization.preprocessor",
    "basic.07_classes.struct"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/preprocessor/conditional.html"
  ]
}
*/

#include <cassert>

// 用 #ifndef 查询保护宏, 用 #define 标记已处理的声明, 用 #endif 结束保护块.
#ifndef HANDBOOK_RECORD_DEFINED
#define HANDBOOK_RECORD_DEFINED
struct Record {
    int value;
};
#endif

// 在同一文件中再次处理相同保护块, 展示包含保护机制.
// 第二次遇到相同的 #ifndef 时,宏已经定义,整块代码被跳过,因此不会重复定义 Record
#ifndef HANDBOOK_RECORD_DEFINED
#define HANDBOOK_RECORD_DEFINED
struct Record {
    int value;
};
#endif

int main() {
    Record record = {7};
    assert(record.value == 7);
}

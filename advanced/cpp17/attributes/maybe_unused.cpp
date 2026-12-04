/* demo-meta
{
  "id": "advanced.attributes.maybe_unused",
  "learned": false,
  "title": "maybe_unused 标记预留变量",
  "standard": "c++17",
  "section": "attributes",
  "kind": "language",
  "tags": [
    "attributes",
    "maybe_unused"
  ],
  "knowledge_points": [
    "预留变量声明",
    " 抑制未使用诊断",
    " 正常使用其他变量"
  ],
  "prerequisites": [
    "basic.01_values.variables"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/attributes/maybe_unused.html"
  ]
}
*/

#include <cassert>

int main() {
    // 属性表示这个声明可能暂未使用, 供编译器抑制相应诊断.
    [[maybe_unused]] int reserved = 7;
    int active = 3;
    assert(active == 3);
}

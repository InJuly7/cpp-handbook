/* demo-meta
{
  "id": "basic.12_organization.declaration_definition",
  "title": "声明与定义",
  "standard": "c++98",
  "section": "12_organization",
  "kind": "language",
  "tags": [
    "organization",
    "declaration_definition"
  ],
  "knowledge_points": [
    "extern 变量声明",
    "函数原型先于调用",
    "在同一翻译单元提供唯一定义",
    "通过函数更新全局对象"
  ],
  "prerequisites": [
    "basic.01_values.variables",
    "basic.04_functions.value_parameters"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/definition.html"
  ]
}
*/

#include <cassert>

extern int total;
int add_to_total(int amount);
int main() {
    assert(total == 3);
    int result = add_to_total(4);
    assert(result == 7 && total == 7);
}
int total = 3;
int add_to_total(int amount) {
    total += amount;
    return total;
}

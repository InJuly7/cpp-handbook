/* demo-meta
{
  "id": "basic.12_organization.declaration_definition",
  "learned": false,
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

// 用 extern 声明 int 变量 total.
// 这里只声明名字和类型, 后面的 int total = 3 提供对象定义.
extern int total;
// 声明函数 add_to_total, int 形参名为 amount, 返回类型为 int.
// 函数声明让前面的 main 可以调用后面才定义的函数.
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

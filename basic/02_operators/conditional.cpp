/* demo-meta
{
  "id": "basic.02_operators.conditional",
  "learned": true,
  "title": "条件运算符",
  "standard": "c++98",
  "section": "02_operators",
  "kind": "language",
  "tags": [
    "operators",
    "conditional"
  ],
  "prerequisites": [
    "basic.02_operators.comparison",
    "basic.04_functions.reference_parameters"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/operator_other.html"
  ],
  "knowledge_points": [
    "条件运算符选择结果",
    "同类型左值分支返回引用"
  ]
}
*/

#include <cassert>

int main() {
    int a = 3;
    int b = 5;
    // 用条件表达式 a < b ? a : b 初始化 smaller; ?: 称条件运算符.
    // 条件成立选择 a, 否则选择 b; 这里把选中的值复制给 smaller.
    int smaller = a < b ? a : b;
    assert(smaller == 3);
    // 两个分支都是同类型左值时, 结果也可直接绑定到选中的对象.
    // 左值表达式指向一个具体对象
    int& selected = a < b ? a : b;
    selected = 7;
    assert(a == 7 && b == 5);
}

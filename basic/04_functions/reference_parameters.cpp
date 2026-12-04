/* demo-meta
{
  "id": "basic.04_functions.reference_parameters",
  "learned": true,
  "title": "引用参数修改实参",
  "standard": "c++98",
  "section": "04_functions",
  "kind": "language",
  "tags": [
    "functions",
    "reference_parameters"
  ],
  "prerequisites": [
    "basic.04_functions.value_parameters"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/reference.html"
  ],
  "knowledge_points": [
    "引用参数",
    "通过引用交换实参",
    "引用作为对象别名"
  ]
}
*/

#include <cassert>

// 引用形参直接绑定实参对象, 对 a, b 赋值会修改调用者的数据.
void swap_values(int& a, int& b) {
    int saved = a;
    a = b;
    b = saved;
}

int main() {
    int a = 2;
    int b = 5;
    swap_values(a, b);
    assert(a == 5 && b == 2);
    // 引用是已有对象的别名, 通过 alias 赋值就是修改 a.
    int& alias = a;
    alias = 9;
    assert(a == 9);
}

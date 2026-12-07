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

// 形参 a, b 都是 int 类型的左值引用, 调用时分别绑定到对应的实参对象.
// 形参是实参对象的别名, 对 a, b 赋值会修改调用者的数据.
void swap_values(int& a, int& b) {
    int saved = a;
    a = b;
    b = saved;
}

int main() {
    int a = 2;
    int b = 5;
    // a, b 是 int 类型的对象; 对象不只指类的实例.
    swap_values(a, b);
    assert(a == 5 && b == 2);
    // alias 是 int 类型的左值引用, 绑定到对象 a; 通过 alias 赋值就是修改 a.
    int& alias = a;
    alias = 9;
    assert(a == 9);
    assert(&alias == &a);

    // 引用不能重新绑定; alias = b 修改 a 的值, 不改变 alias 与 a 的绑定.
    alias = b;  // 把 b 的值赋给 a.
    assert(a == 2 && alias == 2);
    assert(&alias == &a);
}

/* demo-meta
{
  "id": "basic.04_functions.overloading",
  "learned": true,
  "title": "函数重载",
  "standard": "c++98",
  "section": "04_functions",
  "kind": "language",
  "tags": [
    "functions",
    "overloading"
  ],
  "prerequisites": [
    "basic.04_functions.value_parameters",
    "basic.01_values.fundamental_types"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/overload_resolution.html"
  ],
  "knowledge_points": [
    "同名函数不同参数类型",
    "根据 int 或 double 实参选择重载"
  ]
}
*/

#include <cassert>

// 同名函数可按形参类型重载; 调用时根据实参类型选择.
// 函数重载: 函数名相同, 形参类型或数量不同.
int twice(int value) { return value * 2; }
double twice(double value) { return value * 2.0; }

int main() {
    assert(twice(3) == 6);
    assert(twice(1.25) == 2.5);
}

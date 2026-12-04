/* demo-meta
{
  "id": "basic.01_values.scope",
  "learned": true,
  "title": "块作用域与遮蔽",
  "standard": "c++98",
  "section": "01_values",
  "kind": "language",
  "tags": [
    "values",
    "scope"
  ],
  "prerequisites": [
    "basic.01_values.variables"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/scope.html"
  ],
  "knowledge_points": [
    "块作用域",
    "同名局部变量遮蔽",
    "离开内层作用域后的名字查找"
  ]
}
*/

#include <cassert>

int main() {
    int value = 3;
    {
        // 在内层块作用域定义同名 int 变量 value.
        // 内层 value 遮蔽外层同名变量, 两个对象各自保存值.
        int value = 8;
        assert(value == 8);
    }
    assert(value == 3);
}

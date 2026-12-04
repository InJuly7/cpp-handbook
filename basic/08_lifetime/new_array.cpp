/* demo-meta
{
  "id": "basic.08_lifetime.new_array",
  "learned": false,
  "title": "动态数组与 delete[]",
  "standard": "c++03",
  "section": "08_lifetime",
  "kind": "language",
  "tags": [
    "lifetime",
    "new_array"
  ],
  "prerequisites": [
    "basic.08_lifetime.new_delete",
    "basic.05_arrays.array"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/delete.html"
  ],
  "knowledge_points": [
    "new[] 值初始化数组元素",
    "下标访问",
    "delete[] 释放数组"
  ]
}
*/

#include <cassert>

int main() {
    // 用 new[] 创建含 3 个 int 元素的动态数组, 用所得指针初始化 values.
    // new[] 后的 () 将各 int 元素值初始化为 0; 释放时配对使用 delete[].
    int* values = new int[3]();
    assert(values[0] == 0 && values[2] == 0);
    values[1] = 8;
    assert(values[1] == 8);
    delete[] values;
}

/* demo-meta
{
  "id": "advanced.type_system.range_for",
  "learned": true,
  "title": "范围 for 循环",
  "standard": "c++11",
  "section": "type_system",
  "kind": "language",
  "tags": [
    "type_system",
    "range_for"
  ],
  "knowledge_points": [
    "按值遍历复制元素",
    " 引用遍历修改元素",
    " const 引用遍历只读元素"
  ],
  "prerequisites": [
    "basic.05_arrays.array",
    "basic.04_functions.reference_parameters"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/range-for.html"
  ]
}
*/

#include <cassert>

int main() {
    int values[] = {1, 2, 3};
    // 按值遍历修改副本; int& 遍历修改元素, const int& 遍历只读访问.
    // 用范围 for 遍历 values, 每轮用当前元素初始化 int 变量 value.
    for (int value : values) {
        value += 1;
        assert(value >= 2);
    }
    assert(values[0] == 1);
    // 每轮用 int& 变量 value 绑定当前元素; 下方的 const int& 提供只读访问.
    for (int& value : values) {
        value *= 2;
    }
    // {2, 4, 6}
    int sum = 0;
    for (const int& value : values) {
        sum += value;
    }
    assert(values[0] == 2 && sum == 12);
}

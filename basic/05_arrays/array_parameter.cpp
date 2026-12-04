/* demo-meta
{
  "id": "basic.05_arrays.array_parameter",
  "learned": true,
  "title": "数组参数与显式长度",
  "standard": "c++98",
  "section": "05_arrays",
  "kind": "language",
  "tags": [
    "arrays",
    "array_parameter"
  ],
  "prerequisites": [
    "basic.05_arrays.array",
    "basic.06_pointers.pointer_const",
    "basic.04_functions.value_parameters"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/array.html"
  ],
  "knowledge_points": [
    "数组实参转换为指针",
    "显式传入长度",
    "const 指针参数",
    "数组求和"
  ]
}
*/

#include <cassert>
#include <cstddef>

// 数组传到这里成为首元素指针, 长度通过独立参数 count 提供.
int sum(const int* values, std::size_t count) {
    int result = 0;
    for (std::size_t i = 0; i < count; ++i) {
        result += values[i];
    }
    return result;
}

int main() {
    // 定义 int 数组 values, 用 {1, 3, 5} 对它进行聚合初始化, 元素个数由初值推导为 3.
    int values[] = {1, 3, 5};
    int result = sum(values, 3);
    assert(result == 9);
}

/* demo-meta
{
  "id": "basic.01_values.sizeof_operator",
  "learned": true,
  "title": "sizeof 与未求值操作数",
  "standard": "c++98",
  "section": "01_values",
  "kind": "language",
  "tags": [
    "values",
    "sizeof_operator"
  ],
  "knowledge_points": [
    "sizeof 查询类型和表达式的字节数",
    "普通表达式操作数不被求值",
    "数组长度由总大小与元素大小计算",
    "字节的位数由 CHAR_BIT 查询"
  ],
  "prerequisites": [
    "basic.01_values.fundamental_types",
    "basic.05_arrays.array",
    "basic.04_functions.value_parameters"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/sizeof.html"
  ]
}
*/

#include <cassert>
#include <cstddef>
#include <climits>

int calls = 0;
int probe() {
    ++calls;
    return 3;
}
int main() {
    // 用 sizeof(probe()) 查询表达式 probe() 的类型大小, 初始化 std::size_t 变量 bytes.
    // sizeof 的表达式操作数不被求值, 这里的 probe() 保持未调用.
    // std::size_t 是实现定义的无符号整数类型, 可能是 unsigned int 或 unsigned long 等.
    // 具体类型和字节数取决于实现, 不固定为 unsigned long 或 8 字节.
    std::size_t bytes = sizeof(probe());
    assert(calls == 0);
    assert(bytes == sizeof(int));
    int values[3] = {1, 2, 3};
    assert(sizeof(values) / sizeof(values[0]) == 3);
    // 一个字节含多少位由 CHAR_BIT 给出, 与 sizeof 的字节数分开看.
    assert(sizeof(char) == 1 && CHAR_BIT >= 8);
}

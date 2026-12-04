/* demo-meta
{
  "id": "basic.06_pointers.array_pointer",
  "learned": false,
  "title": "指向数组的指针",
  "standard": "c++98",
  "section": "06_pointers",
  "kind": "language",
  "tags": [
    "pointers",
    "array_pointer"
  ],
  "knowledge_points": [
    "用括号声明数组指针",
    "解引用后得到整行数组",
    "指针递增跨越一个数组元素",
    "用元素类型计算行长度"
  ],
  "prerequisites": [
    "basic.05_arrays.multidimensional",
    "basic.06_pointers.pointer_arithmetic"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/array.html"
  ]
}
*/

#include <cassert>

int main() {
    int rows[2][3] = {{1, 2, 3}, {4, 5, 6}};
    // 定义数组指针 row, 指向含 3 个 int 元素的数组, 用 rows 初始化它.
    // row 指向一整行 int[3]; *row 得到该行, ++row 跨到下一行.
    int(*row)[3] = rows;
    assert((*row)[1] == 2);
    assert(sizeof(*row) / sizeof((*row)[0]) == 3);
    ++row;
    assert(row[0][0] == 4 && row[0][2] == 6);
    (*row)[1] = 9;
    assert(rows[1][1] == 9);
}

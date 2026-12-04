/* demo-meta
{
  "id": "basic.05_arrays.multidimensional",
  "learned": true,
  "title": "二维数组",
  "standard": "c++98",
  "section": "05_arrays",
  "kind": "language",
  "tags": [
    "arrays",
    "multidimensional"
  ],
  "prerequisites": [
    "basic.05_arrays.array"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/array.html"
  ],
  "knowledge_points": [
    "二维数组初始化",
    "行列下标",
    "嵌套循环遍历"
  ]
}
*/

#include <cassert>

int main() {
    // 定义二维数组 grid, 可说"2 行 3 列", 也可说"含 2 个 int[3] 元素的数组".
    // 两层下标依次选择行和列.
    int grid[2][3] = {{1, 2, 3}, {4, 5, 6}};
    int sum = 0;
    for (int row = 0; row < 2; ++row) {
        for (int col = 0; col < 3; ++col) {
            sum += grid[row][col];
        }
    }
    assert(grid[1][2] == 6 && sum == 21);
}

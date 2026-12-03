/* demo-meta
{
  "id": "basic.05_arrays.multidimensional",
  "title": "二维数组",
  "standard": "c++98",
  "section": "05_arrays",
  "kind": "language",
  "tags": [
    "arrays",
    "multidimensional"
  ],
  "prerequisites": [
    "basic.03_control_flow.for_loop"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/array.html"
  ]
}
*/

#include <cassert>

int main() {
    int grid[2][3] = {{1, 2, 3}, {4, 5, 6}};
    int sum = 0;
    for (int row = 0; row < 2; ++row) {
        for (int col = 0; col < 3; ++col) {
            sum += grid[row][col];
        }
    }
    assert(grid[1][2] == 6 && sum == 21);
}

/* demo-meta
{
  "id": "advanced.library.std_array",
  "learned": false,
  "title": "array 固定大小容器",
  "standard": "c++11",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "std_array"
  ],
  "knowledge_points": [
    "固定元素数量",
    " 双层花括号初始化",
    " size 与 at 访问",
    " 与原生数组的类型区别"
  ],
  "prerequisites": [
    "basic.05_arrays.array"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/container/array.html"
  ]
}
*/

#include <cassert>
#include <array>

int main() {
    // array 把元素类型和固定数量写进类型, 并提供 size, at, fill 等容器接口.
    std::array<int, 3> values = {{1, 2, 3}};
    assert(values.size() == 3 && values.at(1) == 2);
    values.fill(7);
    assert(values.front() == 7 && values.back() == 7);
    std::array<int, 0> empty = {{}};
    assert(empty.empty());
}

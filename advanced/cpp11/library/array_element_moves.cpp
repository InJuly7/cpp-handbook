/* demo-meta
{
  "id": "advanced.library.array_element_moves",
  "learned": false,
  "title": "array 逐元素转移所有权",
  "standard": "c++11",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "array_element_moves"
  ],
  "knowledge_points": [
    "array 的移动分别构造各个元素",
    "unique_ptr 元素移动后为空",
    "vector 的移动接管动态存储",
    "按资源结果验证而非假定移动耗时"
  ],
  "prerequisites": [
    "advanced.library.std_array",
    "advanced.library.unique_ptr",
    "advanced.object_model.move_semantics",
    "advanced.type_system.auto_deduction"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/container/array.html"
  ]
}
*/

#include <cassert>
#include <array>
#include <memory>
#include <utility>
#include <vector>

int main() {
    std::array<std::unique_ptr<int>, 2> source;
    source[0].reset(new int(3));
    source[1].reset(new int(7));
    // array 的元素直接存于对象内, 移动时分别移动各个 unique_ptr 元素.
    // 用 std::move(source) 移动构造 moved, 逐个移动 array 中的独占指针元素.
    auto moved = std::move(source);
    assert(!source[0] && !source[1] && *moved[0] == 3 && *moved[1] == 7);
    std::vector<std::unique_ptr<int>> dynamic;
    dynamic.emplace_back(new int(9));
    // 这里 vector 的移动构造接管动态存储, 与 array 的逐元素移动分开看.
    auto owned = std::move(dynamic);
    assert(owned.size() == 1 && *owned[0] == 9);
}

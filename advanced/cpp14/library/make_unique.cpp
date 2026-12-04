/* demo-meta
{
  "id": "advanced.library.make_unique",
  "learned": false,
  "title": "make_unique 创建独占对象",
  "standard": "c++14",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "make_unique"
  ],
  "knowledge_points": [
    "创建单个对象",
    " 创建值初始化数组",
    " 通过 unique_ptr 管理生命周期"
  ],
  "prerequisites": [
    "advanced.library.unique_ptr",
    "advanced.type_system.auto_deduction"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/memory/unique_ptr/make_unique.html"
  ]
}
*/

#include <cassert>
#include <memory>

int main() {
    auto value = std::make_unique<int>(7);
    // 数组形式接收元素数量, 各 int 元素值初始化为 0.
    auto values = std::make_unique<int[]>(3);
    assert(*value == 7);
    assert(values[0] == 0 && values[2] == 0);
    values[1] = 5;
    assert(values[1] == 5);
}

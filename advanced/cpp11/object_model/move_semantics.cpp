/* demo-meta
{
  "id": "advanced.object_model.move_semantics",
  "learned": true,
  "title": "移动与有效的移后对象",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "move_semantics"
  ],
  "knowledge_points": [
    "std::move 转为右值表达式",
    " 移动构造标准容器",
    " 重新赋值后使用移后对象"
  ],
  "prerequisites": [
    "advanced.type_system.list_initialization",
    "basic.08_lifetime.copy_constructor",
    "advanced.object_model.rvalue_references",
    "basic.14_containers.vector"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/utility/move.html"
  ]
}
*/

#include <cassert>
#include <vector>
#include <utility>

int main() {
    std::vector<int> original{1, 2, 3};
    // 用 std::move(original) 直接初始化 moved.
    // std::move 产生将亡值, 由 vector 的移动构造接管内容.
    std::vector<int> moved(std::move(original));
    assert(moved.size() == 3 && moved[2] == 3);
    // 移后状态有效, 具体内容由类型的接口约定决定.
    original.assign(1, 7);
    assert(original.size() == 1 && original[0] == 7);
}

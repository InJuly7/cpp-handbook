/* demo-meta
{
  "id": "advanced.lambdas.move_capture",
  "learned": false,
  "title": "移动捕获独占资源",
  "standard": "c++14",
  "section": "lambdas",
  "kind": "language",
  "tags": [
    "lambdas",
    "move_capture"
  ],
  "knowledge_points": [
    "初始化捕获转移 unique_ptr 所有权",
    "初始化表达式可直接创建资源",
    "闭包可移动而不可拷贝",
    "移动闭包后由新闭包使用资源"
  ],
  "prerequisites": [
    "advanced.lambdas.init_capture",
    "advanced.library.make_unique"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/lambda.html"
  ]
}
*/

#include <cassert>
#include <memory>
#include <type_traits>
#include <utility>

int main() {
    auto owner = std::make_unique<int>(7);
    // 初始化捕获移动接管资源; unique_ptr 成员让闭包可移动而不可拷贝.
    auto read = [owner = std::move(owner)] { return *owner; };
    static_assert(!std::is_copy_constructible<decltype(read)>::value, "unique capture");
    static_assert(std::is_move_constructible<decltype(read)>::value, "movable closure");
    assert(!owner);
    auto moved = std::move(read);
    auto direct = [value = std::make_unique<int>(9)] { return *value; };
    assert(moved() == 7 && direct() == 9);
}

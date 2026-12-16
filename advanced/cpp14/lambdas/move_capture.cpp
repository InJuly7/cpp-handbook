/* demo-meta
{
  "id": "advanced.lambdas.move_capture",
  "learned": true,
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
    // 捕获列表右边的 owner 是外层变量, 左边的 owner 属于闭包.
    // 移动构造后, 闭包接管资源, 外层 owner 为空.
    auto read = [owner = std::move(owner)] { return *owner; };

    // 闭包里保存了 unique_ptr, 所以 read 可以移动构造, 不能拷贝构造.
    // is_copy_constructible 检查能否用该闭包类型的 const 左值引用构造同类型对象.
    // is_move_constructible 检查能否用该闭包类型的右值构造同类型对象.
    static_assert(!std::is_copy_constructible<decltype(read)>::value, "unique capture");
    static_assert(std::is_move_constructible<decltype(read)>::value, "movable closure");
    assert(!owner);

    // 移动 read 后, 由 moved 独占这个值为 7 的 int 对象.
    auto moved = std::move(read);
    assert(moved() == 7);

    // 也可以在捕获列表中直接创建资源, 由 direct 里的 value 独占.
    auto direct = [value = std::make_unique<int>(9)] { return *value; };
    assert(direct() == 9);
}

/* demo-meta
{
  "id": "advanced.lambdas.bind_move_storage",
  "learned": true,
  "title": "bind 保存移动资源并传入 Lambda",
  "standard": "c++11",
  "section": "lambdas",
  "kind": "language",
  "tags": [
    "lambdas",
    "bind_move_storage"
  ],
  "knowledge_points": [
    "bind 移动保存右值实参",
    "调用时将保存对象作为左值传给 Lambda",
    "const 引用参数读取资源",
    "可变引用参数更新 bind 内部状态"
  ],
  "prerequisites": [
    "advanced.library.unique_ptr",
    "advanced.lambdas.lambda_captures",
    "advanced.lambdas.bind_placeholders"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/utility/functional/bind.html"
  ]
}
*/

#include <cassert>
#include <functional>
#include <memory>
#include <utility>
#include <vector>

int main() {
    std::unique_ptr<int> owner(new int(6));
    // std::bind 的第一个实参是 Lambda, 它读取智能指针指向的整数.
    // 第二个实参 std::move(owner) 是将亡值表达式, 仍指代 owner.
    // 创建 read 时, 所保存的 unique_ptr 由 owner 移动构造, owner 随后为空.
    // std::bind 用它移动构造内部的 unique_ptr.
    auto read = std::bind([](const std::unique_ptr<int>& value) { return *value; }, std::move(owner));
    // 调用 read() 时, const 左值引用 value 绑定到 read 内部的 unique_ptr.
    assert(!owner && read() == 6);

    std::vector<int> values{2, 4};
    // std::bind 的第一个实参是 Lambda, 它向 data 末尾追加 1, 再返回元素个数.
    // 第二个实参 std::move(values) 是将亡值表达式, 仍指代 values.
    // 创建 grow 时, std::bind 用它移动构造另一个 vector, 把 {2, 4} 存在 grow 里.
    // 移动后的 values 仍可赋值, 但不能假定它此时为空.
    auto grow = std::bind(
        [](std::vector<int>& data) {
            data.push_back(1);
            return data.size();
        },
        std::move(values));

    // 每次调用 grow() 时, 左值引用 data 都绑定到 grow 内部的 vector.
    // 第一次调用时追加 1, 得到 {2, 4, 1}.
    auto first_size = grow();
    assert(first_size == 3);

    // 给外面的 values 赋值, grow 里的 vector 仍是 {2, 4, 1}.
    values = {9};
    assert(values.size() == 1);

    // 第二次调用时, 在 {2, 4, 1} 后面再追加 1, 得到 {2, 4, 1, 1}.
    auto second_size = grow();
    assert(second_size == 4);
}

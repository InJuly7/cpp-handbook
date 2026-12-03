/* demo-meta
{
  "id": "advanced.lambdas.bind_move_storage",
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
    "advanced.lambdas.lambda_captures"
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
    auto read = std::bind([](const std::unique_ptr<int>& value) { return *value; }, std::move(owner));
    std::vector<int> values{2, 4};
    auto grow = std::bind([](std::vector<int>& data) {
        data.push_back(1);
        return data.size();
    }, std::move(values));
    values = {9};
    auto first_size = grow();
    auto second_size = grow();
    assert(!owner && read() == 6);
    assert(first_size == 3 && second_size == 4 && values.size() == 1);
}

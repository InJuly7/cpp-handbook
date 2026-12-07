/* demo-meta
{
  "id": "advanced.lambdas.bind_reference_storage",
  "learned": false,
  "title": "bind 的副本与显式引用保存",
  "standard": "c++11",
  "section": "lambdas",
  "kind": "language",
  "tags": [
    "lambdas",
    "bind_reference_storage"
  ],
  "knowledge_points": [
    "普通 bind 实参按衰退后的类型保存",
    "std::ref 请求引用语义",
    "Lambda 的值捕获和引用捕获明确表达依赖",
    "存储方式独立于目标函数形参的 const 引用"
  ],
  "prerequisites": [
    "advanced.lambdas.lambda_captures",
    "advanced.lambdas.bind_placeholders",
    "advanced.library.reference_wrapper"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/utility/functional/bind.html"
  ]
}
*/

#include <cassert>
#include <functional>

int read(const int& value) { return value; }
int main() {
    int value = 3;
    // 目标函数接收 const 引用, 但 bind 仍默认保存实参的值副本.
    auto copied = std::bind(read, value);
    // std::ref 改为保存对原对象的引用语义, 后续可观察 value 的新值.
    // 将 std::ref(value) 创建的引用包装器绑定给 read, 用绑定结果初始化 referenced.
    auto referenced = std::bind(read, std::ref(value));
    auto snapshot = [value] { return read(value); };
    auto live = [&value] { return read(value); };
    value = 8;
    assert(copied() == 3 && snapshot() == 3);
    assert(referenced() == 8 && live() == 8);
}

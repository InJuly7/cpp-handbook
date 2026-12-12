/* demo-meta
{
  "id": "advanced.lambdas.bind_reference_storage",
  "learned": true,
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
    // 创建 copied 时, std::bind 保存一个值为 3 的 int 副本.
    // 调用 copied() 时, read 的 const int& 形参绑定到这个副本.
    auto copied = std::bind(read, value);
    // 创建 referenced 时, std::bind 保存 std::ref(value) 返回的引用包装器.
    // 调用 referenced() 时, std::bind 解开包装器, 把 main 里的 value 传给 read.
    auto referenced = std::bind(read, std::ref(value));

    // 用 Lambda 表达同样的区别. [value] 保存副本, [&value] 引用原变量.
    auto snapshot = [value] { return read(value); };
    auto live = [&value] { return read(value); };

    // 赋值前四个对象都能读到 3. 赋值后只有 referenced 和 live 读到 8.
    value = 8;
    assert(copied() == 3 && snapshot() == 3);
    assert(referenced() == 8 && live() == 8);
}

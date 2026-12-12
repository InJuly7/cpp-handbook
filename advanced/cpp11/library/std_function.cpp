/* demo-meta
{
  "id": "advanced.library.std_function",
  "learned": true,
  "title": "function 保存可调用对象",
  "standard": "c++11",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "std_function"
  ],
  "knowledge_points": [
    "保存普通函数",
    " 保存捕获 Lambda",
    " 重新绑定可调用对象",
    " 检查空包装器"
  ],
  "prerequisites": [
    "advanced.lambdas.lambda_captures",
    "basic.04_functions.function_pointer"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/utility/functional/function.html"
  ]
}
*/

#include <cassert>
#include <functional>

int twice(int value) { return value * 2; }
int main() {
    // 定义调用包装器 operation, 用指向 twice 的函数指针初始化.
    // 函数签名/模板实参 int(int) 描述 operation 的调用方式: 接收一个 int, 返回 int.
    std::function<int(int)> operation = twice;
    assert(operation(3) == 6);
    int offset = 4;
    // 给 operation 赋值, 用 Lambda 生成的闭包对象替换原来保存的函数指针.
    // 新目标可以有不同的类型, 只要它可复制, 能用一个 int 调用, 且结果能隐式转换为 int.
    operation = [offset](int value) { return value + offset; };
    assert(operation(3) == 7);
    std::function<int(int)> empty;
    assert(!empty);
}

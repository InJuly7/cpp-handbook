/* demo-meta
{
  "id": "advanced.library.std_function",
  "learned": false,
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
    // function 按调用签名统一包装不同可调用类型, 可重新绑定兼容签名的对象.
    // 用函数 twice 初始化调用包装器 operation, int(int) 表示接收 int 并返回 int 的签名.
    std::function<int(int)> operation = twice;
    assert(operation(3) == 6);
    int offset = 4;
    operation = [offset](int value) { return value + offset; };
    assert(operation(3) == 7);
    std::function<int(int)> empty;
    assert(!empty);
}

/* demo-meta
{
  "id": "basic.11_exceptions.throw_catch",
  "learned": true,
  "title": "抛出与捕获异常",
  "standard": "c++98",
  "section": "11_exceptions",
  "kind": "language",
  "tags": [
    "exceptions",
    "throw_catch"
  ],
  "prerequisites": [
    "basic.04_functions.value_parameters",
    "basic.03_control_flow.if_else",
    "basic.04_functions.const_reference"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/throw.html"
  ],
  "knowledge_points": [
    "throw 标准异常",
    "try 与 catch",
    "按 const 引用捕获",
    "what() 读取错误信息"
  ]
}
*/

#include <cassert>
#include <stdexcept>
#include <string>

int divide(int a, int b) {
    if (b == 0) {
        // 用 throw 表达式抛出以 "zero divisor" 构造的 std::invalid_argument 异常对象.
        // throw 抛出异常并离开当前执行路径, 沿调用链寻找匹配的 catch 负责处理.
        throw std::invalid_argument("zero divisor");
    }
    return a / b;
}

int main() {
    assert(divide(8, 2) == 4);
    bool caught = false;
    // try 块包含受异常处理器保护的调用,
    try {
        divide(8, 0);
    } catch (const std::invalid_argument& error) {  // catch 声明 const invalid_argument 左值引用 error.
        // 按 const 引用捕获异常, what() 返回其错误说明.
        caught = std::string(error.what()) == "zero divisor";
    }
    assert(caught);
}

/* demo-meta
{
  "id": "basic.11_exceptions.rethrow",
  "learned": true,
  "title": "重抛保留原异常",
  "standard": "c++98",
  "section": "11_exceptions",
  "kind": "language",
  "tags": [
    "exceptions",
    "rethrow"
  ],
  "prerequisites": [
    "basic.11_exceptions.throw_catch",
    "basic.09_inheritance.base_class"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/throw.html"
  ],
  "knowledge_points": [
    "按基类引用捕获",
    "throw 重抛原异常",
    "外层按原类型捕获"
  ]
}
*/

#include <cassert>
#include <exception>
#include <stdexcept>
#include <string>

void forward_error() {
    try {
        throw std::runtime_error("failed");
    } catch (const std::exception&) { // 先被内部的 catch (const std::exception&) 捕获
        // std::runtime_error 继承自 std::exception, 基类引用也能捕获它, 绑定的异常对象仍然是 std::runtime_error 类型
        // 空操作数的 throw 重抛当前异常, 保留原来的 std::runtime_error 类型.
        throw;
    }
}

int main() {
    bool caught = false;
    try {
        forward_error();
    } catch (const std::runtime_error& error) {
        caught = std::string(error.what()) == "failed";
    }
    assert(caught);
}

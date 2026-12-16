/* demo-meta
{
  "id": "advanced.lambdas.generic_lambda",
  "learned": true,
  "title": "泛型 Lambda",
  "standard": "c++14",
  "section": "lambdas",
  "kind": "language",
  "tags": [
    "lambdas",
    "generic_lambda"
  ],
  "knowledge_points": [
    "auto 形参使调用运算符成为模板",
    " 不同类型分别实例化",
    " 返回类型随表达式推导"
  ],
  "prerequisites": [
    "advanced.lambdas.lambda_captures",
    "advanced.type_system.return_deduction"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/lambda.html"
  ]
}
*/

#include <cassert>
#include <string>

int main() {
    // 用泛型 Lambda 初始化 twice. 形参写成 const auto&, 闭包的 operator() 就是函数模板.
    auto twice = [](const auto& value) { return value + value; };

    // const 左值引用既可以绑定左值, 也可以绑定右值(纯右值和将亡值).
    // 三次调用分别实例化 operator(), 返回类型由 value + value 推导.
    // 前两次做加法, 最后一次拼接字符串.
    assert(twice(3) == 6);
    assert(twice(0.5) == 1.0);
    // std::string("ab") 是纯右值; 字符串字面量 "ab" 是 const char[3] 类型的左值.
    assert(twice(std::string("ab")) == "abab");
}

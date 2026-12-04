/* demo-meta
{
  "id": "advanced.lambdas.generic_lambda",
  "learned": false,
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
    // Lambda 的 auto 形参使 operator() 成为模板, 每种实参类型分别实例化.
    auto twice = [](const auto& value) { return value + value; };
    assert(twice(3) == 6);
    assert(twice(0.5) == 1.0);
    assert(twice(std::string("ab")) == "abab");
}

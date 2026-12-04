/* demo-meta
{
  "id": "advanced.lambdas.closure_types",
  "title": "闭包类型身份与副本状态",
  "standard": "c++11",
  "section": "lambdas",
  "kind": "language",
  "tags": [
    "lambdas",
    "closure_types"
  ],
  "knowledge_points": [
    "同一 Lambda 的副本具有相同闭包类型",
    "不同 Lambda 表达式具有不同类型",
    "mutable 更新各自的值捕获副本"
  ],
  "prerequisites": [
    "advanced.lambdas.lambda_captures",
    "advanced.metaprogramming.type_traits"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/lambda.html"
  ]
}
*/

#include <cassert>
#include <type_traits>

int main() {
    int seed = 0;
    auto first = [seed]() mutable { return ++seed; };
    auto second = first;
    auto other = [seed]() mutable { return ++seed; };
    static_assert(std::is_same<decltype(first), decltype(second)>::value, "same closure class");
    static_assert(!std::is_same<decltype(first), decltype(other)>::value, "distinct lambda expressions");
    int a = first();
    int b = second();
    int c = first();
    assert(a == 1 && b == 1 && c == 2 && seed == 0);
}

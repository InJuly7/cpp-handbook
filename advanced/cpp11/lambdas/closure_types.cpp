/* demo-meta
{
  "id": "advanced.lambdas.closure_types",
  "learned": true,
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
    "advanced.metaprogramming.is_same"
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

    // 不加 mutable 时, 闭包的 operator() 默认为 const 成员函数.
    // seed + 1 只计算结果, 不修改按值捕获的 seed 副本.
    auto read_only = [seed]() { return seed + 1; };
    int read_1 = read_only();
    int read_2 = read_only();
    assert(read_1 == 1 && read_2 == 1);

    // mutable 使 operator() 不再带有默认的 const 限定, 可以给 seed 副本赋值.
    // ++seed 递增闭包中的副本, 下次调用时保留新值, 外层的 seed 不变.
    auto first = [seed]() mutable { return ++seed; };
    auto second = first;
    // 不同 Lambda 表达式生成不同闭包类型, 拷贝 first 则保留同一类型.
    // 用另一条 Lambda 表达式初始化 other; 上方的 second 由 first 复制初始化.
    auto other = [seed]() mutable { return ++seed; };
    static_assert(std::is_same<decltype(first), decltype(second)>::value, "same closure class");
    static_assert(!std::is_same<decltype(first), decltype(other)>::value, "distinct lambda expressions");
    // first 和 second 各有一份 seed, 递增其中一份不会影响另一份.
    int a = first();
    int b = second();
    int c = first();
    assert(a == 1 && b == 1);
    assert(c == 2 && seed == 0);
}

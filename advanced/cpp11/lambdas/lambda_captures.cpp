/* demo-meta
{
  "id": "advanced.lambdas.lambda_captures",
  "learned": true,
  "title": "Lambda 捕获与可变闭包",
  "standard": "c++11",
  "section": "lambdas",
  "kind": "language",
  "tags": [
    "lambdas",
    "lambda_captures"
  ],
  "knowledge_points": [
    "按值捕获保存快照",
    " 按引用捕获修改外部变量",
    " mutable 修改闭包内部副本"
  ],
  "prerequisites": [
    "advanced.type_system.auto_deduction",
    "basic.04_functions.reference_parameters"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/lambda.html"
  ]
}
*/

#include <cassert>

int main() {
    int value = 3;
    // 闭包 (closure) 是一个能在调用时使用它创建时捕获的外层变量的函数.
    // 用 Lambda 初始化闭包对象 snapshot, 捕获列表 [value] 按值捕获 value.
    // 创建 snapshot 时, 把外层变量 value 当时的值复制到闭包里.
    auto snapshot = [value]() { return value; };
    // 用按引用捕获 value 的 Lambda 初始化 update, amount 是调用形参.
    // 调用 update 时, 函数体直接修改外层的 value.
    auto update = [&value](int amount) { value += amount; };
    update(2);
    // 即使后面修改了 value, 但 snapshot 仍然捕获的是 value 旧值
    assert(value == 5 && snapshot() == 3);
    // mutable 允许修改闭包中的副本, 该副本随同一个闭包的多次调用保留.
    // 用带 mutable 的按值捕获 Lambda 初始化 counter, 函数体返回 ++value.
    auto counter = [value]() mutable { return ++value; };
    int first = counter();
    int second = counter();
    assert(first == 6 && second == 7 && value == 5);
}

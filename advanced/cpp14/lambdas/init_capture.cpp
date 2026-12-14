/* demo-meta
{
  "id": "advanced.lambdas.init_capture",
  "learned": true,
  "title": "Lambda 初始化捕获",
  "standard": "c++14",
  "section": "lambdas",
  "kind": "language",
  "tags": [
    "lambdas",
    "init_capture"
  ],
  "knowledge_points": [
    "捕获时声明新名字",
    " 用表达式初始化闭包成员",
    " mutable 更新捕获状态"
  ],
  "prerequisites": [
    "advanced.lambdas.lambda_captures"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/lambda.html"
  ]
}
*/

#include <cassert>

int main() {
    int initial = 3;
    // 创建 counter 时, 用 initial * 2 的结果 6 初始化捕获名 count.
    // 不加 mutable 时, 闭包的 operator() 默认为 const 成员函数.
    // mutable 使 operator() 不再带有默认的 const 限定, 可以给 count 副本赋值.
    auto counter = [count = initial * 2]() mutable { return ++count; };

    // 此后修改 initial 不影响闭包里的 count.
    initial = 9;
    // mutable 允许修改 count. 第一次调用把它加到 7, 第二次接着加到 8.
    int first = counter();
    int second = counter();
    assert(first == 7 && second == 8 && initial == 9);
}

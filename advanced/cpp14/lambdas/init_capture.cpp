/* demo-meta
{
  "id": "advanced.lambdas.init_capture",
  "learned": false,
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
    // 初始化捕获声明闭包自己的 count, 用创建时 initial * 2 的值初始化.
    auto counter = [count = initial * 2]() mutable { return ++count; };
    initial = 9;
    int first = counter();
    int second = counter();
    assert(first == 7 && second == 8 && initial == 9);
}

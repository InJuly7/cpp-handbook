/* demo-meta
{
  "id": "advanced.lambdas.static_storage_access",
  "learned": false,
  "title": "闭包访问静态存储期对象",
  "standard": "c++11",
  "section": "lambdas",
  "kind": "language",
  "tags": [
    "lambdas",
    "static_storage_access"
  ],
  "knowledge_points": [
    "静态存储期对象通过名称访问",
    "空捕获列表也可读取静态对象",
    "局部值快照与静态对象变化独立"
  ],
  "prerequisites": [
    "advanced.lambdas.lambda_captures",
    "basic.12_organization.static_local"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/lambda.html"
  ]
}
*/

#include <cassert>

int main() {
    static int threshold = 3;
    // 用空捕获列表的 Lambda 初始化 live, 函数体直接通过名称读取 threshold.
    auto live = [](int value) { return value >= threshold; };
    int copy = threshold;
    auto snapshot = [copy](int value) { return value >= copy; };
    threshold = 7;
    assert(!live(5) && snapshot(5));
    // threshold 具有静态存储期, 此处访问它并不经过捕获.
}

/* demo-meta
{
  "id": "advanced.lambdas.static_storage_access",
  "learned": true,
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

struct ThresholdResult {
    bool passed;
    int limit;
};

int main() {
    static int threshold = 3;
    // 用空捕获列表的 Lambda 初始化 live.
    // threshold 具有静态存储期, 调用时直接通过名称访问它, 无需捕获.
    auto live = [](int value) { return ThresholdResult{value >= threshold, threshold}; };
    int copy = threshold;
    auto snapshot = [copy](int value) { return ThresholdResult{value >= copy, copy}; };

    // 修改前, 两个闭包都用 3 进行比较.
    const auto live_before = live(5);
    const auto snapshot_before = snapshot(5);
    assert(live_before.passed);
    assert(live_before.limit == 3);
    assert(snapshot_before.passed);
    assert(snapshot_before.limit == 3);

    threshold = 7;

    // 修改后, live 读取新值 7, snapshot 仍使用按值捕获的 3.
    const auto live_after = live(5);
    const auto snapshot_after = snapshot(5);
    assert(!live_after.passed);
    assert(live_after.limit == 7);
    assert(snapshot_after.passed);
    assert(snapshot_after.limit == 3);
}

/* demo-meta
{
  "id": "advanced.lambdas.this_capture_lifetime",
  "learned": true,
  "title": "捕获 this 与保存成员快照",
  "standard": "c++11",
  "section": "lambdas",
  "kind": "language",
  "tags": [
    "lambdas",
    "this_capture_lifetime"
  ],
  "knowledge_points": [
    "this 捕获保存对象指针而非成员副本",
    "复制局部成员值让闭包独立于原对象",
    "原对象存活时才调用依赖 this 的闭包"
  ],
  "prerequisites": [
    "advanced.lambdas.lambda_captures",
    "advanced.library.std_function"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/lambda.html"
  ]
}
*/

#include <cassert>
#include <functional>

struct ThresholdResult {
    bool passed;
    int limit;
};

class Threshold {
    int limit_;

   public:
    explicit Threshold(int value) : limit_(value) {}
    void set(int value) { limit_ = value; }
    std::function<ThresholdResult(int)> live() const {
        // 捕获 this 保存指针, 调用时读取原对象的成员, 依赖原对象仍存活.
        // 返回捕获 this 的 Lambda, 通过保存的 this 指针读取 limit_.
        return [this](int value) { return ThresholdResult{value >= limit_, limit_}; };
    }
    std::function<ThresholdResult(int)> snapshot() const {
        int copy = limit_;
        // 先把成员复制到局部值再捕获, 返回闭包就拥有独立快照.
        return [copy](int value) { return ThresholdResult{value >= copy, copy}; };
    }
};

int main() {
    std::function<ThresholdResult(int)> saved;
    {
        Threshold threshold(4);
        auto live = threshold.live();
        saved = threshold.snapshot();

        // 修改前, 两个闭包都用 4 进行比较.
        const auto live_before = live(5);
        const auto saved_before = saved(5);
        assert(live_before.passed);
        assert(live_before.limit == 4);
        assert(saved_before.passed);
        assert(saved_before.limit == 4);

        threshold.set(6);

        // 修改后, live 通过 this 读取新值 6, saved 仍使用按值捕获的 4.
        const auto live_after = live(5);
        const auto saved_after = saved(5);
        assert(!live_after.passed);
        assert(live_after.limit == 6);
        assert(saved_after.passed);
        assert(saved_after.limit == 4);
    }
    // threshold 销毁后, saved 仍可使用自己的快照.
    const auto after_destruction = saved(5);
    assert(after_destruction.passed);
    assert(after_destruction.limit == 4);
}

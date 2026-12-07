/* demo-meta
{
  "id": "advanced.lambdas.this_capture_lifetime",
  "learned": false,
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

class Threshold {
    int limit_;

   public:
    explicit Threshold(int value) : limit_(value) {}
    void set(int value) { limit_ = value; }
    std::function<bool(int)> live() const {
        // 捕获 this 保存指针, 调用时读取原对象的成员, 依赖原对象仍存活.
        // 返回捕获 this 的 Lambda, 通过保存的 this 指针读取 limit_.
        return [this](int value) { return value >= limit_; };
    }
    std::function<bool(int)> snapshot() const {
        int copy = limit_;
        // 先把成员复制到局部值再捕获, 返回闭包就拥有独立快照.
        return [copy](int value) { return value >= copy; };
    }
};
int main() {
    std::function<bool(int)> saved;
    {
        Threshold threshold(4);
        auto live = threshold.live();
        saved = threshold.snapshot();
        threshold.set(6);
        assert(!live(5) && saved(5));
    }
    assert(saved(5));
}

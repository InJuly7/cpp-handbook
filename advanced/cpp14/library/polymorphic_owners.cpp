/* demo-meta
{
  "id": "advanced.library.polymorphic_owners",
  "learned": false,
  "title": "独占所有权的多态容器",
  "standard": "c++14",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "polymorphic_owners"
  ],
  "knowledge_points": [
    "容器保存 unique_ptr 基类指针",
    "make_unique 创建派生对象",
    "基类接口保留动态分派",
    "作用域统一管理所有对象生命周期"
  ],
  "prerequisites": [
    "advanced.library.make_unique",
    "basic.09_inheritance.abstract_class",
    "basic.14_containers.vector"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/memory/unique_ptr.html"
  ]
}
*/

#include <cassert>
#include <memory>
#include <vector>

struct Source {
    virtual ~Source() = default;
    virtual int value() const = 0;
};
class Constant : public Source {
    int value_;

   public:
    explicit Constant(int value) : value_(value) {}
    int value() const override { return value_; }
};
int main() {
    // 容器通过基类独占指针持有派生对象, 同时保留多态调用和自动清理.
    std::vector<std::unique_ptr<Source>> objects;
    objects.push_back(std::make_unique<Constant>(3));
    objects.push_back(std::make_unique<Constant>(7));
    int sum = 0;
    for (const auto& object : objects) {
        sum += object->value();
    }
    assert(objects.size() == 2 && sum == 10);
}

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
    // 通过 Source* 删除对象时, 虚析构函数保证先调用派生类的析构函数.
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
    // objects 的元素类型是 unique_ptr<Source>. 容器销毁时, 每个元素释放自己管理的对象.
    std::vector<std::unique_ptr<Source>> objects;
    // make_unique 创建 Constant 对象, 插入时把所有权从 unique_ptr<Constant> 转给容器元素.
    objects.push_back(std::make_unique<Constant>(3));
    objects.push_back(std::make_unique<Constant>(7));
    int sum = 0;
    for (const auto& object : objects) {
        // 通过基类指针调用虚函数, 两次都调用 Constant::value(), 分别得到 3 和 7.
        sum += object->value();
    }
    assert(objects.size() == 2 && sum == 10);
}

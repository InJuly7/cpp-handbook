/* demo-meta
{
  "id": "advanced.library.polymorphic_owners",
  "learned": true,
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
#include <utility>
#include <vector>

// 用枚举值作下标, 分别记录两个析构函数的调用次数.
enum Event { DestroyConstant, DestroySource, EventCount };
static int calls[EventCount] = {};

struct Source {
    // 通过 Source* 删除对象时, 虚析构函数保证先调用派生类的析构函数.
    virtual ~Source() {
        // 进入 ~Source() 时, 当前对象的 ~Constant() 已执行, 所以它的调用次数多 1.
        assert(calls[DestroyConstant] == calls[DestroySource] + 1);
        ++calls[DestroySource];
    }
    virtual int value() const = 0;
};

class Constant : public Source {
    int value_;

   public:
    explicit Constant(int value) : value_(value) {}
    ~Constant() override { ++calls[DestroyConstant]; }
    int value() const override { return value_; }
};

int main() {
    {
        std::vector<std::unique_ptr<Source>> objects;

        // make_unique 创建 Constant 对象, 返回管理它的 unique_ptr<Constant>.
        auto derived = std::make_unique<Constant>(3);
        // std::move 只把 derived 转成右值. 移动构造 base 时, base 接管同一个 Constant 对象.
        std::unique_ptr<Source> base = std::move(derived);
        assert(!derived && base->value() == 3);
        // push_back 移动构造容器元素, 把所有权从 base 转给 objects[0].
        objects.push_back(std::move(base));
        assert(!base && objects[0]->value() == 3);

        // std::make_unique<Constant>(7) 是右值, 可以直接传给 push_back, 无需写 std::move.
        // 返回的 unique_ptr<Constant> 先隐式转换为临时的 unique_ptr<Source>,
        // 再由 push_back 移动构造容器元素.
        objects.push_back(std::make_unique<Constant>(7));
        int sum = 0;
        for (const auto& object : objects) {
            // 通过基类指针调用虚函数, 两次都调用 Constant::value(), 分别得到 3 和 7.
            sum += object->value();
        }
        assert(objects.size() == 2 && sum == 10);
        assert(calls[DestroyConstant] == 0 && calls[DestroySource] == 0);
        // 离开作用域时, objects 的每个 unique_ptr<Source> 都通过 Source* 删除所管理的对象.
    }
    // 两个对象都先执行 ~Constant(), 再执行 ~Source().
    assert(calls[DestroyConstant] == 2 && calls[DestroySource] == 2);
}

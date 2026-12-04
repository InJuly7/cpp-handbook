/* demo-meta
{
  "id": "advanced.library.unique_polymorphic_factory",
  "learned": false,
  "title": "工厂返回带局部删除器的独占指针",
  "standard": "c++14",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "unique_polymorphic_factory"
  ],
  "knowledge_points": [
    "auto 返回类型封装局部 Lambda 删除器",
    "转发参数构造派生对象",
    "虚析构配合基类接口",
    "删除器状态随所有权移动"
  ],
  "prerequisites": [
    "advanced.library.unique_custom_deleters",
    "advanced.type_system.return_deduction",
    "advanced.object_model.perfect_forwarding"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/memory/unique_ptr.html"
  ]
}
*/

#include <cassert>
#include <memory>
#include <utility>

struct Shape {
    virtual ~Shape() = default;
    virtual int measure() const = 0;
};
struct Square : Shape {
    int side;
    explicit Square(int value) : side(value) {}
    int measure() const override { return side * side; }
};
// auto 返回类型保留局部 Lambda 删除器的具体类型, 调用者用 auto 接收即可.
template <class... Args>
auto make_shape(int& deleted, Args&&... args) {
    auto cleanup = [&deleted](Shape* shape) noexcept {
        ++deleted;
        delete shape;
    };
    std::unique_ptr<Shape, decltype(cleanup)> result(nullptr, cleanup);
    result.reset(new Square(std::forward<Args>(args)...));
    return result;
}
int main() {
    int deleted = 0;
    {
        auto original = make_shape(deleted, 4);
        auto moved = std::move(original);
        assert(!original && moved->measure() == 16);
    }
    assert(deleted == 1);
}

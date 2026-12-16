/* demo-meta
{
  "id": "advanced.library.unique_polymorphic_factory",
  "learned": true,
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
    "reset 替换对象时调用删除器释放旧对象",
    "虚析构配合基类接口",
    "删除器状态随所有权移动"
  ],
  "prerequisites": [
    "advanced.library.unique_custom_deleters",
    "advanced.type_system.return_deduction",
    "advanced.object_model.perfect_forwarding"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/memory/unique_ptr.html",
    "https://en.cppreference.com/w/cpp/memory/unique_ptr/reset.html"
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

// make_shape 从 return result 推导返回类型, 调用处无需写出局部 Lambda 的类型.
template <class... Args>
auto make_shape(int& deleted, Args&&... args) {
    auto cleanup = [&deleted](Shape* shape) noexcept {
        ++deleted;
        // Shape 的析构函数是虚函数, 这里会先析构 Square.
        delete shape;
    };
    // decltype(cleanup) 指定删除器类型. result 初始管理边长为 3 的 Square.
    std::unique_ptr<Shape, decltype(cleanup)> result(new Square(3), cleanup);
    assert(result->measure() == 9);
    // 把 args 转发给 Square 的构造函数. reset 先接管新对象, 再调用 cleanup 删除边长为 3 的旧对象.
    result.reset(new Square(std::forward<Args>(args)...));
    return result;
}
int main() {
    int deleted = 0;
    {
        auto original = make_shape(deleted, 4);
        assert(deleted == 1);
        assert(original.get()->measure() == 16);
        // moved 接管对象和删除器, 删除器仍引用 main 里的 deleted.
        auto moved = std::move(original);
        assert(!original && moved->measure() == 16);
    }
    // 离开作用域时, moved 再次调用 cleanup, 删除边长为 4 的 Square.
    assert(deleted == 2);
}

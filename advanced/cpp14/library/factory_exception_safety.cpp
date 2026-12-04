/* demo-meta
{
  "id": "advanced.library.factory_exception_safety",
  "learned": false,
  "title": "智能指针工厂与参数异常安全",
  "standard": "c++14",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "factory_exception_safety"
  ],
  "knowledge_points": [
    "make_shared 和 make_unique 返回已拥有资源的对象",
    "其他实参抛出时已构造的拥有者自动清理",
    "单独语句建立带删除器的所有权",
    "验证清理结果而非实参求值顺序"
  ],
  "prerequisites": [
    "advanced.library.make_unique",
    "advanced.library.shared_ptr",
    "basic.11_exceptions.throw_catch"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/memory/shared_ptr/make_shared.html"
  ]
}
*/

#include <cassert>
#include <memory>
#include <stdexcept>

struct Item {
    int& alive;
    explicit Item(int& count) : alive(count) { ++alive; }
    ~Item() { --alive; }
};
int fail() { throw std::runtime_error("priority unavailable"); }
void consume(std::shared_ptr<Item>, int) {}
void consume(std::unique_ptr<Item>, int) {}
int main() {
    int alive = 0;
    int caught = 0;
    // 工厂返回前已建立所有权, 无论两个实参按何种顺序求值, 抛出后资源都可清理.
    try {
        consume(std::make_shared<Item>(alive), fail());
    } catch (const std::runtime_error&) {
        ++caught;
    }
    assert(alive == 0);
    try {
        consume(std::make_unique<Item>(alive), fail());
    } catch (const std::runtime_error&) {
        ++caught;
    }
    assert(alive == 0);
    int deleted = 0;
    try {
        auto cleanup = [&deleted](Item* p) noexcept {
            ++deleted;
            delete p;
        };
        // 自定义删除器先在独立语句中建立所有权, 再进入可能失败的调用.
        std::shared_ptr<Item> owner(new Item(alive), cleanup);
        consume(owner, fail());
    } catch (const std::runtime_error&) {
        ++caught;
    }
    assert(alive == 0 && caught == 3 && deleted == 1);
}

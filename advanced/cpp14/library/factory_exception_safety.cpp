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

    // alive 记录存活的 Item 个数. 两个实参的求值顺序未指定.
    // 如果 fail 先抛出, 就不会创建 Item.
    // 如果 make_shared 先返回, 抛出异常后智能指针会释放 Item.
    try {
        consume(std::make_shared<Item>(alive), fail());
    } catch (const std::runtime_error&) {
        ++caught;
    }
    assert(alive == 0);

    // make_unique 返回时也已接管 Item. 无论哪种顺序, 进入 catch 时 alive 都是 0.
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
        // 先单独构造 owner, 指定 cleanup 为删除器. 这次调用 fail 前一定已经创建了 Item.
        std::shared_ptr<Item> owner(new Item(alive), cleanup);
        consume(owner, fail());
    } catch (const std::runtime_error&) {
        ++caught;
    }
    // 进入 catch 前, 最后一个 shared_ptr 析构, 调用一次 cleanup 释放 Item.
    assert(alive == 0 && caught == 3 && deleted == 1);
}

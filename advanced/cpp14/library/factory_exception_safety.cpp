/* demo-meta
{
  "id": "advanced.library.factory_exception_safety",
  "learned": true,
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

    // alive 记录存活的 Item 个数. 进入 consume 的函数体前, 需要先对实参求值.
    // 这里每个实参都是函数调用. 尝试取得返回值作为传给 consume 的参数.
    // C++ 没有规定 std::make_shared<Item>(alive) 和 fail() 谁先执行.
    // fail() 抛出异常, 没有返回 int, 所以不会进入 consume 的函数体.
    // 1. 先调用 fail(): 不会创建 Item, alive 一直是 0.
    // 2. 先调用 make_shared: 构造 Item 使 alive 从 0 变为 1. 随后 fail() 抛出异常.
    //    进入 catch 前会发生栈展开 (stack unwinding). 此时已构造的 shared_ptr 自动析构,
    //    释放它管理的 Item, ~Item() 使 alive 从 1 变回 0.
    try {
        consume(std::make_shared<Item>(alive), fail());
    } catch (const std::runtime_error&) {
        ++caught;
    }
    assert(alive == 0);
    assert(caught == 1);

    // 先调用 fail() 时, make_unique 不会执行, alive 保持为 0.
    // 先调用 make_unique 时, unique_ptr 已接管新建的 Item. 随后 fail() 抛出异常,
    // 栈展开时, unique_ptr 析构并释放 Item, 进入 catch 前 alive 已从 1 变回 0.
    try {
        consume(std::make_unique<Item>(alive), fail());
    } catch (const std::runtime_error&) {
        ++caught;
    }
    assert(alive == 0);
    assert(caught == 2);
    int deleted = 0;
    try {
        auto cleanup = [&deleted](Item* p) noexcept {
            ++deleted;
            delete p;
        };
        // 先单独构造 owner, 指定 cleanup 为删除器. 这次调用 fail 前一定已经创建了 Item.
        std::shared_ptr<Item> owner(new Item(alive), cleanup);
        assert(alive == 1);
        consume(owner, fail());
    } catch (const std::runtime_error&) {
        ++caught;
    }
    // 进入 catch 前, 最后一个 shared_ptr 析构, 调用一次 cleanup 释放 Item.
    assert(alive == 0 && caught == 3 && deleted == 1);
}

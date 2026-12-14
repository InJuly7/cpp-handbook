/* demo-meta
{
  "id": "advanced.library.unique_custom_deleters",
  "learned": true,
  "title": "独占指针的删除器类型与异常清理",
  "standard": "c++11",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "unique_custom_deleters"
  ],
  "knowledge_points": [
    "删除器类型是 unique_ptr 类型的一部分",
    "有状态删除器保存清理上下文",
    "异常离开作用域仍执行删除器",
    "函数指针也可作为删除器"
  ],
  "prerequisites": [
    "advanced.library.unique_ptr",
    "advanced.object_model.noexcept",
    "advanced.type_system.decltype",
    "advanced.metaprogramming.is_same"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/memory/unique_ptr.html",
    "https://en.cppreference.com/w/cpp/memory/unique_ptr/~unique_ptr.html"
  ]
}
*/

#include <cassert>
#include <memory>
#include <stdexcept>
#include <type_traits>

struct CountDelete {
    int* count;
    void operator()(int* value) const noexcept {
        // count 指向 main 里的 deleted. ++*count 先解引用, 再把 deleted 加 1.
        ++*count;
        delete value;
    }
};

static int plain_delete_calls = 0;

void plain_delete(int* value) noexcept {
    ++plain_delete_calls;
    delete value;
}

int main() {
    int deleted = 0;
    bool caught = false;
    try {
        // unique_ptr 的第二个模板实参 CountDelete 指定删除器类型.
        // CountDelete{&deleted} 创建一个 CountDelete 临时对象, 用 deleted 的地址初始化成员 count.
        // owner 保存 new int(7) 返回的指针, 也保存带有 deleted 地址的删除器.
        std::unique_ptr<int, CountDelete> owner(new int(7), CountDelete{&deleted});
        assert(*owner == 7);
        // 抛出异常后, 进入 catch 前先析构 owner. 删除器把 deleted 从 0 改为 1, 再释放整数.
        throw std::runtime_error("stop");
    } catch (const std::runtime_error&) {
        caught = true;
    }
    assert(caught && deleted == 1);

    try {
        // decltype(plain_delete) 是函数类型, decltype(&plain_delete) 是函数指针类型.
        // 定义 other, 用作构造实参的 plain_delete 隐式转换为函数指针.
        std::unique_ptr<int, decltype(&plain_delete)> other(new int(9), plain_delete);
        // other 和 owner 都管理 int, 但删除器类型不同, 因而智能指针类型也不同.
        static_assert(!std::is_same<decltype(other), std::unique_ptr<int, CountDelete>>::value, "deleter in type");
        assert(*other == 9);
        assert(plain_delete_calls == 0);
        // 异常离开 try 时, other 析构并调用 plain_delete.
        throw std::runtime_error("stop");
    } catch (const std::runtime_error&) {
        assert(plain_delete_calls == 1);
    }
}

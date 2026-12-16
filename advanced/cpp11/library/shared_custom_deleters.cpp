/* demo-meta
{
  "id": "advanced.library.shared_custom_deleters",
  "learned": true,
  "title": "共享指针隐藏删除器类型",
  "standard": "c++11",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "shared_custom_deleters"
  ],
  "knowledge_points": [
    "用引用成员的初始化演示 Lambda 的引用捕获",
    "不同删除器产生相同 shared_ptr 类型",
    "get_deleter 查询保存的删除器",
    "共享指针可统一存入容器",
    "最后一个拥有者调用各自的删除器"
  ],
  "prerequisites": [
    "advanced.library.shared_ptr",
    "advanced.lambdas.lambda_captures",
    "advanced.object_model.noexcept",
    "advanced.type_system.nullptr",
    "advanced.metaprogramming.is_same"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/memory/shared_ptr.html",
    "https://en.cppreference.com/w/cpp/language/lambda.html"
  ]
}
*/

#include <cassert>
#include <memory>
#include <type_traits>
#include <vector>

// 用手写的函数对象模拟 first_cleanup 的引用捕获. 实际闭包的内部表示由编译器决定.
struct first_cleanup_Lambda {
    int& count;

    // 构造时, 在成员初始化列表中把引用成员 count 绑定到 deleted 所引用的整数.
    explicit first_cleanup_Lambda(int& deleted) noexcept : count(deleted) {}
    // 未使用 mutable 的 Lambda, 其 operator() 默认为 const 成员函数.
    void operator()(int* p) const noexcept {
        ++count;
        delete p;
    }
};

int main() {
    int first_deleted = 0, second_deleted = 0;
    first_cleanup_Lambda cleanup_model(first_deleted);
    assert(cleanup_model.count == 0);

    // 创建 first_cleanup 时就按引用捕获 first_deleted, 调用时才执行 ++first_deleted.
    auto first_cleanup = [&first_deleted](int* p) noexcept {
        ++first_deleted;
        delete p;
    };
    auto second_cleanup = [&second_deleted](int* p) noexcept {
        ++second_deleted;
        delete p;
    };
    // 两条 Lambda 表达式产生不同的闭包类型. first 和 second 各自的控制块保存对应的删除器和管理的对象.
    // 删除器类型不写进 shared_ptr 的模板实参, 所以 first 和 second 都是 shared_ptr<int>.
    std::shared_ptr<int> first(new int(3), first_cleanup);
    std::shared_ptr<int> second(new int(5), second_cleanup);
    // 每条独立的 Lambda 表达式都有唯一的匿名闭包类型.
    static_assert(!std::is_same<decltype(first_cleanup), decltype(second_cleanup)>::value, "different closure types");
    // 不同删除器产生相同 shared_ptr 类型
    static_assert(std::is_same<decltype(first), decltype(second)>::value, "same shared pointer type");
    // get_deleter 按类型查找删除器. first 存的是 first_cleanup, 用 second_cleanup 的类型查会返回空指针.
    assert(std::get_deleter<decltype(first_cleanup)>(first) != nullptr);
    assert(std::get_deleter<decltype(second_cleanup)>(first) == nullptr);
    assert(first.use_count() == 1 && second.use_count() == 1);
    // owners[0] 和 first 共享整数 3, owners[1] 和 second 共享整数 5.
    std::vector<std::shared_ptr<int>> owners{first, second};
    assert(first.use_count() == 2 && second.use_count() == 2);

    // 重置 first 和 second 后, 每个整数都只剩容器中的一个拥有者.
    first.reset();
    second.reset();
    assert(owners[0].use_count() == 1 && owners[1].use_count() == 1);
    assert(first_deleted == 0 && second_deleted == 0);
    // 清空 owners 时, 两个整数各自失去最后一个拥有者, 两个删除器各执行一次.
    owners.clear();
    assert(first_deleted == 1 && second_deleted == 1);
    // first_cleanup 修改了 first_deleted, 通过 cleanup_model.count 也能读到新值.
    assert(cleanup_model.count == 1);
}

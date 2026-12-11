/* demo-meta
{
  "id": "advanced.object_model.ref_qualified_access",
  "learned": true,
  "title": "按对象值类别选择成员访问",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "ref_qualified_access"
  ],
  "knowledge_points": [
    "左值限定成员返回可修改引用",
    "右值限定成员转移资源并返回值",
    "临时对象的资源以拥有所有权的值接收",
    "const 左值具有只读访问接口"
  ],
  "prerequisites": [
    "advanced.object_model.move_semantics",
    "advanced.type_system.auto_deduction",
    "advanced.metaprogramming.is_same"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/member_functions.html"
  ]
}
*/

#include <cassert>
#include <type_traits>
#include <utility>
#include <vector>

class Batch {
    std::vector<int> values_{2, 4};

   public:
    // 选择 data 的重载时, 用 . 左侧的表达式匹配隐式对象参数.
    // 隐式对象参数就是成员函数用来接收"这次要操作哪个对象"的参数. 它的实参写在 . 左边, 所以即使 data() 的括号是空的, 编译器仍然会拿左边的对象来选重载
    // data() 末尾的 & 使隐式对象参数按 Batch& 匹配, 返回 values_ 的可修改左值引用.
    std::vector<int>& data() & { return values_; }
    // data() 末尾的 const& 使隐式对象参数按 const Batch& 匹配, 返回 values_ 的只读左值引用.
    const std::vector<int>& data() const& { return values_; }
    // data() 末尾的 && 使隐式对象参数按 Batch&& 匹配, 将 values_ 移动到按值返回的结果.
    // 返回的 vector 拥有自己的资源, 临时 Batch 析构后仍可使用.
    std::vector<int> data() && { return std::move(values_); }
};
int main() {
    Batch batch;
    const Batch& fixed = batch;
    static_assert(std::is_same<decltype(batch.data()), std::vector<int>&>::value, "lvalue accessor");
    static_assert(std::is_same<decltype(fixed.data()), const std::vector<int>&>::value, "const accessor");
    static_assert(std::is_same<decltype(Batch{}.data()), std::vector<int>>::value, "owned result");
    // 左值访问器虽返回引用, 这里 auto 按值接收, 得到独立副本.
    auto snapshot = batch.data();
    batch.data()[0] = 9;
    auto owned = Batch{}.data();
    // auto 推导为 std::vector<int>, snapshot 保存 batch.data() 返回容器的副本.
    assert(snapshot[0] == 2 && snapshot[1] == 4);
    assert(batch.data()[0] == 9 && batch.data()[1] == 4);
    assert(owned[0] == 2 && owned[1] == 4);
}

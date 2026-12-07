/* demo-meta
{
  "id": "advanced.object_model.ref_qualified_access",
  "learned": false,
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
    // 定义带 & 引用限定的 data, 返回 values_ 的左值引用; 下方保留 const 左值访问重载.
    std::vector<int>& data() & { return values_; }
    const std::vector<int>& data() const& { return values_; }
    // 右值访问器返回拥有资源的值, 临时 Batch 析构后结果仍可继续使用.
    // 定义带 && 引用限定的 data, 将 values_ 移动到按值返回的结果.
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
    assert(snapshot[0] == 2 && batch.data()[0] == 9 && owned[1] == 4);
}

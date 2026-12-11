/* demo-meta
{
  "id": "advanced.object_model.return_move_eligibility",
  "learned": true,
  "title": "返回局部对象和引用形参",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "return_move_eligibility"
  ],
  "knowledge_points": [
    "局部对象直接 return 保留 NRVO 和隐式移动机会",
    "传值形参可隐式移动到结果",
    "C++11 的右值引用形参显式移动",
    "转发引用按原值类别构造返回值"
  ],
  "prerequisites": [
    "advanced.object_model.move_semantics",
    "advanced.object_model.perfect_forwarding",
    "advanced.type_system.auto_deduction",
    "advanced.library.unique_ptr"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/copy_elision.html"
  ]
}
*/

#include <cassert>
#include <memory>
#include <string>
#include <utility>

std::unique_ptr<int> make_value() {
    std::unique_ptr<int> local(new int(8));
    // 直接返回局部对象保留 NRVO 机会, 未消除时可隐式移动到返回结果.
    // NRVO (具名返回值优化): 编译器可以把具名局部对象 local 直接构造到返回结果的位置, 省掉一次移动
    // 用了 NRVO: local 和返回结果是同一个对象. 它按返回结果的生命周期销毁, 因此函数结束后仍可存活.
    // 没用 NRVO: 先从 local 移动构造返回结果, 再销毁 local. 这时 local 已经是空的 unique_ptr, 它原来管理的对象已由返回结果接管.
    return local;
    // return std::move(local); 会妨碍 NRVO, 直接返回局部对象即可.
}
// return_parameter 按值接收 value, 用具名形参作为返回表达式.
// unique_ptr 不可拷贝; 调用 return_parameter(std::move(first)) 时移动构造按值形参 value.
// value 是独立的 unique_ptr 对象, 在进入函数体前完成初始化.
// 按值形参/函数体局部变量(make_value接口)的 return 特殊规则: 隐式移动来构造返回结果
// 按值形参不能做 NRVO, 直接隐式移动
std::unique_ptr<int> return_parameter(std::unique_ptr<int> value) { return value; }
// 面向这里的 C++11 规则, 对右值引用形参需要显式移动以构造返回值, 对按值形参适用隐式移动.
// C++20 起, 此右值引用形参可作为隐式移动来源.
std::unique_ptr<int> return_reference(std::unique_ptr<int>&& value) { return std::move(value); }
template <class T>
std::string return_forwarded(T&& value) {
    return std::forward<T>(value);
}
int main() {
    auto first = make_value();
    assert(first);
    auto second = return_parameter(std::move(first));
    assert(!first && second && *second == 8);
    // std::move(second) 用一个指代 second 的将亡值表达式, 初始化右值引用 value
    // 将亡: 该表达式指代一个对象(second), 并允许把它当作移动的来源(std::move(second)), 对象什么时候销毁由该对象的生命周期决定
    // 将亡值: 该表达式的值类别, 它属于右值, 与纯右值共同构成右值类别
    auto third = return_reference(std::move(second));
    assert(!first && !second && *third == 8);

    std::string source = "east";
    // 传入左值, 转发后的返回表达式调用拷贝构造.
    auto copy = return_forwarded(source);
    // 传入右值, 转发后的返回表达式调用移动构造.
    auto owned = return_forwarded(std::string("west"));
    assert(source == "east" && copy == "east" && owned == "west");
    // return std::move(local); 会妨碍 NRVO, 直接返回局部对象即可.
}

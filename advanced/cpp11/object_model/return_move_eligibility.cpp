/* demo-meta
{
  "id": "advanced.object_model.return_move_eligibility",
  "learned": false,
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
    return local;
}
// return_parameter 按值接收 value, 用具名形参作为返回表达式.
std::unique_ptr<int> return_parameter(std::unique_ptr<int> value) { return value; }
// 面向这里的 C++11 规则, 对右值引用形参显式移动以构造返回值.
std::unique_ptr<int> return_reference(std::unique_ptr<int>&& value) { return std::move(value); }
template <class T>
std::string return_forwarded(T&& value) {
    return std::forward<T>(value);
}
int main() {
    auto first = make_value();
    auto second = return_parameter(std::move(first));
    auto third = return_reference(std::move(second));
    assert(!first && !second && *third == 8);
    std::string source = "east";
    auto copy = return_forwarded(source);
    auto owned = return_forwarded(std::string("west"));
    assert(source == "east" && copy == "east" && owned == "west");
    // return std::move(local); 会妨碍 NRVO, 直接返回局部对象即可.
}

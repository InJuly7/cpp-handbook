/* demo-meta
{
  "id": "advanced.object_model.assignment_parameter_strategies",
  "learned": false,
  "title": "已有对象的引用赋值与按值接收",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "assignment_parameter_strategies"
  ],
  "knowledge_points": [
    "const 引用接口向已有对象拷贝赋值",
    "按值接口先构造形参再移动赋值",
    "结果值相同而资源管理路径可不同",
    "存储复用策略由实现决定"
  ],
  "prerequisites": [
    "basic.08_lifetime.copy_assignment",
    "advanced.object_model.move_semantics"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/string/basic_string/operator%3D.html"
  ]
}
*/

#include <cassert>
#include <string>
#include <utility>

class Buffer {
    std::string value_;

   public:
    explicit Buffer(std::string value) : value_(std::move(value)) {}
    void copy_from(const std::string& value) { value_ = value; }
    // 按值接口先构造形参, 再移动赋值到成员; const 引用接口直接向成员拷贝赋值.
    // 定义按值接收 std::string 的 take_value, 用 std::move(value) 对 value_ 执行移动赋值.
    void take_value(std::string value) { value_ = std::move(value); }
    const std::string& value() const { return value_; }
};
int main() {
    Buffer copied(std::string(40, 'x'));
    Buffer received(std::string(40, 'x'));
    std::string replacement = "short";
    copied.copy_from(replacement);
    received.take_value(replacement);
    assert(replacement == "short" && copied.value() == "short" && received.value() == "short");
    // 拷贝赋值可复用已有存储, 具体分配次数和容量变化由实现决定.
}

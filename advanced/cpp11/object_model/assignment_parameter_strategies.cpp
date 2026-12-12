/* demo-meta
{
  "id": "advanced.object_model.assignment_parameter_strategies",
  "learned": true,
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
    const std::string repeated(5, 'x');
    assert(repeated == "xxxxx");
    Buffer copied(std::string(40, 'x'));
    assert(copied.value().size() == 40);
    Buffer received(std::string(40, 'x'));
    assert(received.value().size() == 40);
    std::string replacement = "short";
    // 只读引用/const std::string 的左值引用绑定到 replacement, 直接拷贝赋值
    copied.copy_from(replacement);
    assert(copied.value().size() == 5);
    assert(copied.value() == "short");
    // 先拷贝构造, 再移动赋值
    // replacement 是左值, 先用它拷贝构造独立的形参 value
    received.take_value(replacement);
    assert(received.value().size() == 5);
    assert(received.value() == "short");
    assert(replacement == "short");
    // 拷贝赋值可复用已有存储 "x:40" 来放下 "short", 具体分配次数和容量变化由实现决定.
}

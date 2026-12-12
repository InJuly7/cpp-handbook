/* demo-meta
{
  "id": "advanced.object_model.value_parameter_sink",
  "learned": true,
  "title": "按值接收并保存可拷贝参数",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "value_parameter_sink"
  ],
  "knowledge_points": [
    "左值实参先形成独立形参",
    "形参最后一次使用时移动到容器",
    "右值和字符串字面量使用同一接口",
    "调用者的左值保持原值"
  ],
  "prerequisites": [
    "advanced.object_model.move_semantics",
    "basic.14_containers.vector",
    "basic.04_functions.value_parameters"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/function.html"
  ]
}
*/

#include <cassert>
#include <string>
#include <utility>
#include <vector>

class Names {
    std::vector<std::string> values_;

   public:
    // 左值先复制成独立形参, 函数最后一次使用形参时把它移动进容器.
    // 定义按值接收 std::string 的 add, 将 std::move(value) 传给 values_.push_back.
    void add(std::string value) { values_.push_back(std::move(value)); }
    const std::vector<std::string>& values() const { return values_; }
};
int main() {
    Names names;
    std::string source = "oak";
    names.add(source);
    // value 可以通过 std::string 纯右值初始化 也可以通过字面量值初始化 (const char[] 类型的左值)
    // std::string 纯右值
    names.add(std::string("elm"));
    // 字符串字面量 "fir" 是 const char[4] 类型的左值, 转为 const char* 后构造形参 value.
    names.add("fir");
    // 被移动的是从 source 拷贝构造的形参 value, 所以 source 保持原值.
    assert(source == "oak");
    assert(names.values()[0] == "oak" && names.values()[1] == "elm" && names.values()[2] == "fir");
}

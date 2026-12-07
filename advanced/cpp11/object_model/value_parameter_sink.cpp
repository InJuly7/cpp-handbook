/* demo-meta
{
  "id": "advanced.object_model.value_parameter_sink",
  "learned": false,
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
    names.add(std::string("elm"));
    names.add("fir");
    assert(source == "oak");
    assert(names.values()[0] == "oak" && names.values()[1] == "elm" && names.values()[2] == "fir");
}

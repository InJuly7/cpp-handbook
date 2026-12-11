/* demo-meta
{
  "id": "advanced.object_model.typed_overload_alternatives",
  "learned": true,
  "title": "通过明确类型和名称选择接口",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "typed_overload_alternatives"
  ],
  "knowledge_points": [
    "不同名称分别处理文本和索引",
    "const 引用接口复制所需值",
    "按值构造函数接收字符串并移动到成员",
    "明确类型的整数重载接受 short 提升"
  ],
  "prerequisites": [
    "advanced.object_model.move_semantics",
    "basic.13_strings.string_operations",
    "advanced.library.string_conversions",
    "basic.04_functions.overloading"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/overload_resolution.html"
  ]
}
*/

#include <cassert>
#include <string>
#include <utility>
#include <vector>

class Registry {
    std::vector<std::string> names_;

   public:
    void add_name(const std::string& text) { names_.push_back(text); }
    // 用不同名字明确区分文本和索引入口, short 可提升为 int 进入索引接口.
    // 定义接收 int 的 add_index, 与接收 const std::string& 的 add_name 分别处理索引和文本.
    void add_index(int index) { names_.push_back(std::to_string(index)); }
    const std::vector<std::string>& names() const { return names_; }
};
class Entry {
    std::string name_;

   public:
    // 按值接收字符串后移入成员, 接口由确定类型表达所需数据.
    explicit Entry(std::string name) : name_(std::move(name)) {}
    explicit Entry(int index) : name_(std::to_string(index)) {}
    const std::string& name() const { return name_; }
};
int main() {
    std::string text = "oak";
    Registry registry;
    registry.add_name(text);
    assert(registry.names().size() == 1 && registry.names().at(0) == "oak");
    short index = 4;
    registry.add_index(index);
    assert(registry.names().size() == 2 && registry.names().at(1) == "4");
    // short 提升到 int, 重载 Entry(int)构造函数
    // "elm" 从字面量构造字符串
    Entry named(text), indexed(index), literal("elm");
    assert(named.name() == "oak" && indexed.name() == "4" && literal.name() == "elm");
}

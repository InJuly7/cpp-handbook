/* demo-meta
{
  "id": "advanced.object_model.forwarding_setter",
  "learned": false,
  "title": "最后一次使用时转发参数",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "forwarding_setter"
  ],
  "knowledge_points": [
    "转发前先按左值观察参数",
    "forward 让左值保留拷贝语义",
    "右值参数可在最后一次使用时被移动",
    "字符串字面量可直接转发给赋值接口"
  ],
  "prerequisites": [
    "advanced.object_model.perfect_forwarding",
    "basic.13_strings.string_operations",
    "advanced.object_model.value_categories"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/utility/forward.html"
  ]
}
*/

#include <cassert>
#include <string>
#include <utility>

class Label {
    std::string preview_, value_;

   public:
    template <class T>
    void set(T&& text) {
        // 转发前先以左值观察内容, 在最后一次使用时再 forward 给成员赋值.
        preview_ = text;
        // 用 std::forward<T>(text) 的结果给成员 value_ 赋值.
        value_ = std::forward<T>(text);
    }
    const std::string& value() const { return value_; }
    const std::string& preview() const { return preview_; }
};
int main() {
    Label label;
    std::string original = "north";
    label.set(original);
    assert(original == "north" && label.value() == "north");
    label.set(std::string("south"));
    assert(label.preview() == "south" && label.value() == "south");
    label.set("west");
    assert(label.preview() == "west" && label.value() == "west");
}

/* demo-meta
{
  "id": "advanced.object_model.forwarding_setter",
  "learned": true,
  "title": "最后一次使用时转发参数",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "forwarding_setter"
  ],
  "knowledge_points": [
    "先用具名形参读取输入长度",
    "转发左值选择拷贝赋值, 保留源对象的内容",
    "最后转发右值选择移动赋值, 先读到源对象的原始长度",
    "转发字符串字面量选择 const char* 赋值重载"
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
#include <cstddef>
#include <cstring>
#include <string>
#include <utility>

enum class Assignment { none, copy, move, c_string };

struct Text {
    std::string content;
    Assignment assignment = Assignment::none;

    Text() = default;
    explicit Text(const char* input) : content(input) {}

    // 拷贝赋值
    Text& operator=(const Text& source) {
        content = source.content;
        assignment = Assignment::copy;
        return *this;
    }

    // 移动赋值
    Text& operator=(Text&& source) {
        // 移动赋值后, 源字符串仍有效, 但内容未指定; 下方主动清空以便验证顺序.
        content = std::move(source.content);
        // 此示例主动清空源字符串, 让先读取再移动的顺序可验证.
        source.content.clear();
        assignment = Assignment::move;
        return *this;
    }

    Text& operator=(const char* source) {
        content = source;
        assignment = Assignment::c_string;
        return *this;
    }
};

std::size_t input_length(const Text& input) { return input.content.size(); }
std::size_t input_length(const char* input) { return std::strlen(input); }

class Label {
    Text value_;

   public:
    template <class T>
    std::size_t set(T&& text) {
        // 用左值表达式 text 调用 input_length, 先读取输入的长度.
        const auto length = input_length(text);
        // 本例的移动赋值会主动清空源字符串; 若移动后才读长度, 就会得到 0.
        // 拷贝赋值不会修改输入 text 的内容.
        // 所以先读取长度, 再转发 text, 由重载决议选择拷贝, 移动或 const char* 赋值.
        value_ = std::forward<T>(text);
        return length;
    }

    const Text& value() const { return value_; }
};

int main() {
    Label label;
    // 调用带参构造函数
    Text original("north");
    // 重载 input_length(const Text&)
    const auto copied_length = label.set(original);
    assert(copied_length == 5 && original.content == "north");
    // T 推导: Text&,
    assert(label.value().content == "north" && label.value().assignment == Assignment::copy);

    Text movable("south");
    const auto moved_length = label.set(std::move(movable));
    assert(moved_length == 5 && movable.content.empty());
    assert(label.value().content == "south" && label.value().assignment == Assignment::move);

    // 字符串字面量 "west" 是数组左值, T 推导为 const char (&)[5]; 赋值时才转换为 const char*.
    // "west" 作为数组左值进入 set, 给 value_ 赋值时转换为 const char*.
    const auto literal_length = label.set("west");
    assert(literal_length == 4);
    assert(label.value().content == "west" && label.value().assignment == Assignment::c_string);
}

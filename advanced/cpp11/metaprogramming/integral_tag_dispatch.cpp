/* demo-meta
{
  "id": "advanced.metaprogramming.integral_tag_dispatch",
  "learned": true,
  "title": "用类型标签分派整数和文本参数",
  "standard": "c++11",
  "section": "metaprogramming",
  "kind": "language",
  "tags": [
    "metaprogramming",
    "integral_tag_dispatch"
  ],
  "knowledge_points": [
    "移除引用后检查 is_integral",
    "true_type 和 false_type 决定重载",
    "单个转发入口统一接收参数",
    "非整数分支保留原始值类别"
  ],
  "prerequisites": [
    "advanced.metaprogramming.integral_constant",
    "advanced.object_model.perfect_forwarding",
    "advanced.library.string_conversions",
    "advanced.metaprogramming.type_traits"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/types/is_integral.html"
  ]
}
*/

#include <cassert>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

class Registry {
    std::vector<std::string> names_;
    void insert(int index, std::true_type) { names_.push_back(std::to_string(index)); }
    template <class T>
    void insert(T&& text, std::false_type) {
        names_.emplace_back(std::forward<T>(text));
    }

   public:
    template <class T>
    void add(T&& value) {
        // 先去掉推导出的引用再分类, 让 short& 也走整数标签分支.
        using Plain = typename std::remove_reference<T>::type;
        // 类型萃取生成标签对象选择重载, 非整数分支继续按原值类别转发.
        // 调用 insert, 转发 value, 并传入由 std::is_integral<Plain>{} 构造的类型标签.
        // Plain 为 short 时, std::is_integral<Plain> 继承 std::true_type, 构造的标签可匹配整数分支.
        insert(std::forward<T>(value), std::is_integral<Plain>{});
    }
    const std::vector<std::string>& names() const { return names_; }
};
int main() {
    Registry registry;
    short index = 5;
    std::string text = "pine";
    // 标签分派: 用同一个 add(...) 接口, 让编译器根据实参类型选中不同的处理代码.
    registry.add(index);
    registry.add(6);
    registry.add(text);

    // add 的 value 和 insert 的 text 均为 const char (&)[4].
    registry.add("fir");
    assert(registry.names()[0] == "5" && registry.names()[1] == "6");
    assert(registry.names()[2] == "pine" && registry.names()[3] == "fir" && text == "pine");

    // 对于数组左值 "fir", push_back 先隐式构造临时 std::string, 再移动构造新元素.
    // emplace_back 把 "fir" 转发给接收 const char* 的构造函数, 直接调用带参构造函数构造新元素.
}

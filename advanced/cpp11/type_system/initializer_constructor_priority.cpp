/* demo-meta
{
  "id": "advanced.type_system.initializer_constructor_priority",
  "learned": true,
  "title": "列表构造函数的优先级与空列表",
  "standard": "c++11",
  "section": "type_system",
  "kind": "language",
  "tags": [
    "type_system",
    "initializer_constructor_priority"
  ],
  "knowledge_points": [
    "花括号优先匹配 initializer_list 构造函数",
    "空花括号调用默认构造函数",
    "显式空列表与含零元素的列表不同",
    "列表元素不可转换时使用普通重载"
  ],
  "prerequisites": [
    "advanced.type_system.initializer_list",
    "basic.07_classes.constructor",
    "basic.04_functions.overloading"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/list_initialization.html"
  ]
}
*/

#include <cassert>
#include <cstddef>
#include <initializer_list>
#include <string>

struct Choice {
    int route;
    std::size_t count;
    // 默认构造
    Choice() : route(0), count(0) {}
    Choice(int, bool) : route(1), count(0) {}
    Choice(std::initializer_list<int> items) : route(2), count(items.size()) {}
};
struct TextChoice {
    int route;
    TextChoice(int, bool) : route(1) {}
    TextChoice(std::initializer_list<std::string>) : route(2) {}
};
int main() {
    Choice ordinary(4, true);
    assert(ordinary.route == 1 && ordinary.count == 0);
    // 用 {4, true} 直接列表初始化 list. 优先选择 initializer_list 构造, true 转为其中的 int 元素.
    Choice list{4, true};
    assert(list.route == 2 && list.count == 2);
    // 空花括号直接构造 Choice 时用默认构造;
    Choice empty{};
    assert(empty.route == 0 && empty.count == 0);

    // 圆括号内的空列表则传给列表构造.
    // 以空列表作为单个实参直接初始化 explicit_empty;
    Choice explicit_empty({});
    assert(explicit_empty.route == 2 && explicit_empty.count == 0);
    // nested 用嵌套列表初始化, 选择 initializer_list 构造.
    Choice nested{{}};
    // 内层 {} 值初始化一个 int, 外层列表含一个元素.
    assert(nested.route == 2 && nested.count == 1);

    // 4 和 true 不能隐式转化为 std::string, 导致 TextChoice(std::initializer_list<std::string>) 重载不可用
    // 之后把 4 和 true 当成两个独立实参, 匹配 TextChoice(int, bool)
    TextChoice fallback{4, true};
    assert(fallback.route == 1);
}

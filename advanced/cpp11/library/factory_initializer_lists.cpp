/* demo-meta
{
  "id": "advanced.library.factory_initializer_lists",
  "learned": false,
  "title": "智能指针工厂转发列表对象",
  "standard": "c++11",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "factory_initializer_lists"
  ],
  "knowledge_points": [
    "工厂的普通参数使用圆括号构造对象",
    "initializer_list 对象为花括号提供可推导类型",
    "allocate_shared 接收标准分配器"
  ],
  "prerequisites": [
    "advanced.library.shared_ptr",
    "advanced.type_system.auto_brace_deduction",
    "basic.19_library_topics.allocator",
    "advanced.type_system.factory_initialization_syntax"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/memory/shared_ptr/make_shared.html"
  ]
}
*/

#include <cassert>
#include <initializer_list>
#include <memory>
#include <vector>

int main() {
    // 普通实参以圆括号构造 vector, 因此表示 3 个值为 8 的元素.
    auto repeated = std::make_shared<std::vector<int>>(3, 8);
    auto items = {3, 8};
    // 先给花括号序列一个 initializer_list 类型, 工厂即可推导并转发它.
    auto elements = std::make_shared<std::vector<int>>(items);
    // 向 std::allocate_shared<std::vector<int>> 传入分配器和列表对象 items, 用返回的共享指针初始化 allocated.
    auto allocated = std::allocate_shared<std::vector<int>>(std::allocator<std::vector<int>>{}, items);
    assert(repeated->size() == 3 && repeated->at(2) == 8);
    assert(elements->size() == 2 && elements->at(0) == 3);
    assert(*allocated == *elements);
    /*
     * 错误用法, 不执行:
     * 裸花括号没有可供工厂函数参数包推导的类型.
     * GCC 14 诊断示例:
     * too many arguments to function 'std::shared_ptr<typename std::enable_if<(! std::is_array<_Tp>::value), _Tp>::type> std::make_shared(_Args&& ...) [with _Tp = vector<int>; _Args = {}; typename enable_if<(! is_array<_Tp>::value), _Tp>::type = vector<int>]'
     * std::make_shared<std::vector<int>>({3, 8});
     */
}

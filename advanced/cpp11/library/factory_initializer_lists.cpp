/* demo-meta
{
  "id": "advanced.library.factory_initializer_lists",
  "learned": true,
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
    // 工厂函数: 负责创建对象并返回对象或智能指针的函数 std::make_shared<T>(), std::allocate_shared<T>()
    // make_shared 把两个实参转给 vector<int>(3, 8). 3 是数量, 8 是初值, 得到 {8, 8, 8}.
    auto repeated = std::make_shared<std::vector<int>>(3, 8);

    // auto 推导出 items 的类型是 std::initializer_list<int>.
    auto items = {3, 8};
    // 这次 make_shared 只转发一个实参 items. vector 用列表里的两个元素构造出 {3, 8}.
    auto elements = std::make_shared<std::vector<int>>(items);
    assert(repeated->size() == 3 && repeated->at(2) == 8);
    assert(elements->size() == 2 && elements->at(0) == 3);

    // allocate_shared 的第一个实参指定分配器, 只有后面的 items 传给 vector 的构造函数.
    // allocated 和 elements 管理两个独立的 vector, 内容都是 {3, 8}.
    auto allocated = std::allocate_shared<std::vector<int>>(std::allocator<std::vector<int>>{}, items);
    assert(allocated.use_count() == 1 && elements.use_count() == 1 && allocated != elements);
    assert(*allocated == *elements);
    /*
     * 错误用法, 不执行:
     * 裸花括号没有可供工厂函数参数包推导的类型.
     * GCC 14 诊断示例:
     * too many arguments to function 'std::shared_ptr<typename std::enable_if<(! std::is_array<_Tp>::value), _Tp>::type> std::make_shared(_Args&& ...) [with _Tp = vector<int>; _Args = {}; typename enable_if<(! is_array<_Tp>::value), _Tp>::type = vector<int>]'
     * std::make_shared<std::vector<int>>({3, 8});
     */
}

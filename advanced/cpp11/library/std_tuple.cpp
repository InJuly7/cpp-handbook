/* demo-meta
{
  "id": "advanced.library.std_tuple",
  "learned": true,
  "title": "tuple 异构值与解包",
  "standard": "c++11",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "std_tuple"
  ],
  "knowledge_points": [
    "make_tuple 创建异构值",
    " get 按索引访问",
    " tuple_size 查询元素数",
    " tie 赋值到已有变量"
  ],
  "prerequisites": [
    "basic.16_utilities.pair",
    "advanced.type_system.decltype"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/utility/tuple.html"
  ]
}
*/

#include <cassert>
#include <tuple>
#include <string>

int main() {
    // 调用 std::make_tuple, 将 int 和 std::string 实参组成 tuple, 用结果初始化 item.
    std::tuple<int, std::string> item = std::make_tuple(3, std::string("cat"));
    static_assert(std::tuple_size<decltype(item)>::value == 2, "tuple size");
    // 以 0 和 1 为索引模板实参调用 std::get, 分别访问 item 的两个元素.
    assert(std::get<0>(item) == 3 && std::get<1>(item) == "cat");
    int count = 0;
    std::string name;
    // tie 创建引用组成的 tuple, 赋值时分别写入已有变量.
    std::tuple<int&, std::string&> refs = std::tie(count, name);
    refs = item;
    assert(count == 3 && name == "cat");
    std::get<0>(refs) = 10;
    std::get<1>(refs) = "dog";
    assert(count == 10 && name == "dog");
}

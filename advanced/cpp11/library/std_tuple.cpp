/* demo-meta
{
  "id": "advanced.library.std_tuple",
  "learned": false,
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
    std::tuple<int, std::string> item = std::make_tuple(3, std::string("cat"));
    static_assert(std::tuple_size<decltype(item)>::value == 2, "tuple size");
    assert(std::get<0>(item) == 3 && std::get<1>(item) == "cat");
    int count = 0;
    std::string name;
    // tie 创建引用组成的 tuple, 赋值时分别写入已有变量.
    std::tie(count, name) = item;
    assert(count == 3 && name == "cat");
}

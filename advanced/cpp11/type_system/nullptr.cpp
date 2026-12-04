/* demo-meta
{
  "id": "advanced.type_system.nullptr",
  "learned": false,
  "title": "nullptr 与空指针重载",
  "standard": "c++11",
  "section": "type_system",
  "kind": "language",
  "tags": [
    "type_system",
    "nullptr"
  ],
  "knowledge_points": [
    "nullptr_t 独立类型",
    " 隐式转换为对象指针",
    " 与整数 0 的重载差异"
  ],
  "prerequisites": [
    "basic.06_pointers.address_dereference",
    "basic.04_functions.overloading"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/nullptr.html"
  ]
}
*/

#include <cassert>
#include <cstddef>
#include <type_traits>

int select(int) { return 1; }
int select(int*) { return 2; }
int main() {
    int* pointer = nullptr;
    static_assert(std::is_same<decltype(nullptr), std::nullptr_t>::value, "null type");
    assert(pointer == nullptr);
    assert(select(0) == 1);
    // nullptr 具有专门的 nullptr_t 类型, 这里转换为指针并选择指针重载.
    assert(select(nullptr) == 2);
}

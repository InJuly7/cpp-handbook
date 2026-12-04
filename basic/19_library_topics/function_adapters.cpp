/* demo-meta
{
  "id": "basic.19_library_topics.function_adapters",
  "learned": false,
  "title": "C++98 函数适配器",
  "standard": "c++98",
  "section": "19_library_topics",
  "kind": "library",
  "tags": [
    "library_topics",
    "function_adapters"
  ],
  "prerequisites": [
    "basic.15_algorithms.functor_transform",
    "basic.15_algorithms.find_count"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/utility/functional/bind12.html"
  ],
  "knowledge_points": [
    "greater 比较函数对象",
    "bind2nd 绑定第二个参数",
    "find_if 应用谓词"
  ]
}
*/

#include <cassert>
#include <algorithm>
#include <functional>

int main() {
    int values[] = {1, 3, 5};
    // 调用 std::bind2nd, 将 greater<int> 函数对象与第二个实参 2 绑定.
    // 将 greater 的第二个参数固定为 2, 得到检查 元素 > 2 的一元谓词.
    int* found = std::find_if(values, values + 3, std::bind2nd(std::greater<int>(), 2));
    assert(found == values + 1);
}

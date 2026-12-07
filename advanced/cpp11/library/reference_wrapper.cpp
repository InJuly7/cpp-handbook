/* demo-meta
{
  "id": "advanced.library.reference_wrapper",
  "learned": false,
  "title": "ref 与 cref 引用包装器",
  "standard": "c++11",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "reference_wrapper"
  ],
  "knowledge_points": [
    "ref 创建可写引用包装器",
    "cref 创建只读引用包装器",
    "复制包装器后仍引用原对象"
  ],
  "prerequisites": [
    "basic.04_functions.reference_parameters",
    "basic.10_templates.class_template"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/utility/functional/ref.html",
    "https://en.cppreference.com/w/cpp/utility/functional/reference_wrapper.html"
  ]
}
*/

#include <cassert>
#include <functional>

int main() {
    int value = 3;
    // 调用 std::ref(value), 用引用 value 的包装器初始化 writable.
    std::reference_wrapper<int> writable = std::ref(value);
    std::reference_wrapper<int> copy = writable;
    // 调用 std::cref(value), 用只读引用包装器初始化 readable.
    std::reference_wrapper<const int> readable = std::cref(value);

    // copy.get() 返回 value 的引用. 包装器借用 value, 因此 value 必须仍然存活.
    copy.get() = 7;
    assert(value == 7 && writable.get() == 7 && readable.get() == 7);
}

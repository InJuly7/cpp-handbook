/* demo-meta
{
  "id": "advanced.library.reference_wrapper",
  "learned": true,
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
    // std::ref(value) 创建引用包装器 writable. writable.get() 返回 int&, 可以修改 value.
    std::reference_wrapper<int> writable = std::ref(value);
    // 复制的是包装器. copy.get() 和 writable.get() 引用同一个 value.
    std::reference_wrapper<int> copy = writable;
    // std::cref(value) 创建只读包装器 readable. readable.get() 返回 const int&.
    std::reference_wrapper<const int> readable = std::cref(value);

    // 通过 copy 把 value 从 3 改成 7, 再通过 readable 也能读到 7.
    // 包装器不会延长 value 的生命周期, 使用这些引用时 value 必须仍然存活.
    copy.get() = 7;
    assert(value == 7 && writable.get() == 7 && readable.get() == 7);
}

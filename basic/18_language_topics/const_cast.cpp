/* demo-meta
{
  "id": "basic.18_language_topics.const_cast",
  "learned": true,
  "title": "恢复原本可变对象的可写视图",
  "standard": "c++98",
  "section": "18_language_topics",
  "kind": "language",
  "tags": [
    "language_topics",
    "const_cast"
  ],
  "prerequisites": [
    "basic.06_pointers.pointer_const"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/const_cast.html"
  ],
  "knowledge_points": [
    "移除指针视图上的 const",
    "修改原本可变的对象",
    "真正 const 对象的写入边界"
  ]
}
*/

#include <cassert>

int main() {
    int value = 3;
    const int* view = &value;
    // 用 const_cast<int*>(view) 将 view 转换为 int 指针, 初始化 writable.
    // 原对象 value 可变, 这里移除的只是只读指针视图上的 const.
    int* writable = const_cast<int*>(view);
    *writable = 5;
    assert(value == 5);
    /* 对象本身为 const 时, 去掉指针类型上的 const 后写入是未定义行为.
    const int value_ = 10;
    view = &value_;
    writable = const_cast<int*>(view);
    *writable = 20;
    */
}

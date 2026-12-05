/* demo-meta
{
  "id": "basic.06_pointers.const_pointer_copy",
  "learned": true,
  "title": "复制指针时的 const 层次",
  "standard": "c++98",
  "section": "06_pointers",
  "kind": "language",
  "tags": [
    "pointers",
    "const_pointer_copy"
  ],
  "knowledge_points": [
    "复制时允许去掉指针本身的 const",
    "复制保留所指对象的 const",
    "副本可以独立改换指向"
  ],
  "prerequisites": [
    "basic.06_pointers.pointer_const",
    "basic.02_operators.conversions"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/implicit_conversion.html"
  ]
}
*/

#include <cassert>

int main() {
    int first = 3;
    int second = 5;
    const int* const fixed = &first;
    // 复制指针去掉了指针本身的 const, 保留了所指 int 的 const.
    const int* view = fixed;
    view = &second;
    assert(*fixed == 3 && *view == 5);
    int copied = *view;
    copied = 7;
    assert(copied == 7 && second == 5);
    /*
     * 错误用法, 不执行:
     * 复制指针不能丢弃所指 int 的 const 限定.
     * GCC 14 诊断示例:
     * invalid conversion from 'const int*' to 'int*' [-fpermissive]
     * int* writable = fixed;
     */
}

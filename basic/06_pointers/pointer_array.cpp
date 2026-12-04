/* demo-meta
{
  "id": "basic.06_pointers.pointer_array",
  "learned": false,
  "title": "指针数组",
  "standard": "c++98",
  "section": "06_pointers",
  "kind": "language",
  "tags": [
    "pointers",
    "pointer_array"
  ],
  "knowledge_points": [
    "数组元素类型为指针",
    "下标取得指针后解引用",
    "不同元素访问不同对象"
  ],
  "prerequisites": [
    "basic.05_arrays.array",
    "basic.06_pointers.address_dereference"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/array.html"
  ]
}
*/

#include <cassert>

int main() {
    int first = 3;
    int second = 5;
    // 定义指针数组 links, 含 2 个指向 int 的指针, 分别用 first 和 second 的地址初始化.
    // links[1] 取出指针, *links[1] 访问 second.
    int* links[2] = {&first, &second};
    *links[1] = 7;
    assert(*links[0] == 3);
    assert(first == 3 && second == 7);
    assert(sizeof(links) / sizeof(links[0]) == 2);
}

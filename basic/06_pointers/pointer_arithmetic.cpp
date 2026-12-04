/* demo-meta
{
  "id": "basic.06_pointers.pointer_arithmetic",
  "learned": true,
  "title": "数组内指针运算",
  "standard": "c++98",
  "section": "06_pointers",
  "kind": "language",
  "tags": [
    "pointers",
    "pointer_arithmetic"
  ],
  "prerequisites": [
    "basic.06_pointers.address_dereference",
    "basic.05_arrays.array"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/operator_arithmetic.html"
  ],
  "knowledge_points": [
    "数组到指针转换",
    "数组内偏移与距离",
    "尾后指针",
    "半开区间遍历"
  ]
}
*/

#include <cassert>

int main() {
    int values[] = {2, 4, 6};
    // 用数组表达式 values 初始化 begin, 数组在这里转换为指向首元素的指针.
    int* begin = values;
    // 指针加 3 跨过 3 个元素, 得到尾后位置; [begin, end) 包含整个数组.
    int* end = values + 3;
    // end - begin 表示从 begin 到 end 的元素距离, 这里为 3.
    assert(end - begin == 3);
    assert(*(begin + 1) == 4);
    int sum = 0;
    for (int* p = begin; p != end; ++p) {
        sum += *p;
    }
    assert(sum == 12);
    // end 只用于边界比较.
}

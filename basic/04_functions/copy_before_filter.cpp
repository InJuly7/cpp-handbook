/* demo-meta
{
  "id": "basic.04_functions.copy_before_filter",
  "learned": false,
  "title": "形参构造发生在函数体判断之前",
  "standard": "c++98",
  "section": "04_functions",
  "kind": "language",
  "tags": [
    "04_functions",
    "copy_before_filter"
  ],
  "knowledge_points": [
    "按值传入左值时先拷贝形参",
    "函数体过滤无法撤销已发生的拷贝",
    "const 引用在过滤前保持原对象"
  ],
  "prerequisites": [
    "basic.08_lifetime.copy_constructor",
    "basic.04_functions.const_reference"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/copy_initialization.html"
  ]
}
*/

#include <cassert>

struct Candidate {
    int length;
    int* copies;
    Candidate(int size, int& counter) : length(size), copies(&counter) {}
    // 复制指针值后, copies 与 other.copies 指向同一个计数对象; 通过 copies 将它增加 1.
    Candidate(const Candidate& other) : length(other.length), copies(other.copies) { ++*copies; }
};
// 按值接收 Candidate 对象; 传入左值时, 先拷贝构造形参 value, 再进入函数体判断长度.
bool by_value(Candidate value) { return value.length <= 4; }
// value 是 const Candidate 类型的左值引用, 不能通过它修改所绑定对象的 length.
bool by_reference(const Candidate& value) { return value.length <= 4; }
int main() {
    int copies = 0;
    // 用 8 和 copies 初始化 long_name, 数据成员 long_name.copies 指向计数对象 copies.
    Candidate long_name(8, copies);
    // 用 long_name 拷贝构造形参 value, copies 增加到 1; 长度为 8, 函数返回 false.
    bool first = by_value(long_name);
    // 保存按值调用后的拷贝次数; 返回 false 不会撤销已经发生的拷贝.
    int after_value = copies;
    // 形参 value 直接绑定到 long_name, 不拷贝 Candidate 对象; 返回 false, copies 仍为 1.
    bool second = by_reference(long_name);
    assert(!first && !second && after_value == 1 && copies == 1);
}

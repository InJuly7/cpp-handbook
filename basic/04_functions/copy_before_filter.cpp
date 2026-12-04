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
    Candidate(const Candidate& other) : length(other.length), copies(other.copies) { ++*copies; }
};
// 按值形参在进入函数体前完成拷贝, 即使随后过滤掉候选对象.
bool by_value(Candidate value) { return value.length <= 4; }
// const 引用直接检查原对象, 过滤阶段只读访问.
bool by_reference(const Candidate& value) { return value.length <= 4; }
int main() {
    int copies = 0;
    Candidate long_name(8, copies);
    bool first = by_value(long_name);
    int after_value = copies;
    bool second = by_reference(long_name);
    assert(!first && !second && after_value == 1 && copies == 1);
}

/* demo-meta
{
  "id": "basic.18_language_topics.volatile_access",
  "learned": false,
  "title": "volatile 限定对象的显式访问",
  "standard": "c++98",
  "section": "18_language_topics",
  "kind": "language",
  "tags": [
    "18_language_topics",
    "volatile_access"
  ],
  "knowledge_points": [
    "普通 int 与 volatile int 的访问语义对照",
    "通过 volatile 左值执行读取和写入",
    "复制出的普通数值具有独立状态",
    "数值断言不能验证访问是否被优化掉"
  ],
  "prerequisites": [
    "basic.01_values.constants",
    "basic.06_pointers.pointer_const"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/cv.html"
  ]
}
*/

#include <cassert>

int ordinary_access() {
    int value = 3;
    value = 7;
    int first = value;
    int second = value;
    value = 9;
    // 普通对象的这些读写不影响外部可观察行为, 编译器可以直接返回 14.
    return first + second;
}

int volatile_access() {
    // 定义 volatile int 对象 observed, 用 3 初始化它.
    volatile int observed = 3;
    observed = 7;
    int first = observed;
    int second = observed;
    observed = 9;
    // 上面分属不同语句的三次写入和两次读取都需要保留访问语义.
    // 即使最后写入的 9 没有再被读取, 这次 volatile 写入也不能省略.
    return first + second;
}

int main() {
    int ordinary_result = ordinary_access();
    int volatile_result = volatile_access();
    assert(ordinary_result == 14 && volatile_result == 14);
    // 两个函数得到相同数值; assert 无法验证编译器实际保留了哪些访问.
    // 可用 -O2 -S 查看两个独立函数的汇编; 具体指令不是语言保证.

    volatile int observed = 3;
    // 每次经 volatile 左值读取都访问该对象, 复制出的普通 int 保留当次读值.
    int first = observed;
    observed = 7;
    int second = observed;
    observed = 9;
    assert(first == 3 && second == 7 && observed == 9);
    // 真实硬件寄存器的映射和访问协议由平台规定.
    // volatile 提供访问语义, 线程间同步使用原子操作或互斥量.
}

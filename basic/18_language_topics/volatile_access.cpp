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
    "通过 volatile 左值执行读取和写入",
    "复制出的普通数值具有独立状态",
    "示例使用单线程普通对象展示语言访问规则"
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

int main() {
    // 定义 volatile int 对象 observed, 用 3 初始化它.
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

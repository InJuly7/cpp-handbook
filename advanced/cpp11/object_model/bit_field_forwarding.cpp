/* demo-meta
{
  "id": "advanced.object_model.bit_field_forwarding",
  "learned": true,
  "title": "位域转发前提取普通值",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "bit_field_forwarding"
  ],
  "knowledge_points": [
    "位域只验证值而非存储布局",
    "const 引用绑定位域值的临时副本",
    "提取普通整数后再通过引用转发",
    "转发副本和原位域可独立改变"
  ],
  "prerequisites": [
    "advanced.object_model.perfect_forwarding",
    "basic.02_operators.conversions",
    "advanced.type_system.auto_deduction",
    "advanced.type_system.list_initialization"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/bit_field.html"
  ]
}
*/

#include <cassert>
#include <utility>

struct Flags {
    // 声明 unsigned 类型的位域 count, 宽度为 6 位.
    unsigned count : 6;
};
unsigned consume(unsigned value) { return value; }
template <class T>
unsigned relay(T&& value) {
    return consume(std::forward<T>(value));
}
int main() {
    Flags flags{};
    flags.count = 17;
    // const 引用通过临时值绑定位域, snapshot 保存的是当时的副本.
    const unsigned& snapshot = flags.count;
    // 先取得普通整数对象, 转发引用就能正常绑定这个对象.
    auto copy = static_cast<unsigned>(flags.count);
    unsigned result = relay(copy);
    assert(result == 17);

    // flags.count 位域宽度限制只能表示 0 到 63. 直接写入大于 63 的结果由实现定义.
    flags.count = 36;
    assert(flags.count == 36);
    assert(snapshot == 17);
    assert(copy == 17);

    // copy 和 result 是普通 unsigned 变量, 不受到位域宽度限制.
    copy = 100;
    assert(copy == 100);
    result = 100;
    assert(result == 100);
    assert(flags.count == 36);

    /*
     * 错误用法, 不执行:
     * 转发左值时形成的非 const 引用(unsigned&)不能直接绑定位域(flags.count).
     * GCC 14 诊断示例:
     * cannot bind bit-field 'flags.Flags::count' to 'unsigned int&'
     * relay(flags.count);
     */
}

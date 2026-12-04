/* demo-meta
{
  "id": "basic.02_operators.binary_fields",
  "learned": true,
  "title": "位掩码拆分与组合字段",
  "standard": "c++98",
  "section": "02_operators",
  "kind": "language",
  "tags": [
    "operators",
    "binary_fields"
  ],
  "knowledge_points": [
    "用移位与掩码拆分外部二进制格式",
    "字段的相对位位置",
    "从字段重新组合编码"
  ],
  "prerequisites": [
    "basic.02_operators.bitwise",
    "basic.07_classes.struct"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/operator_arithmetic.html"
  ]
}
*/

#include <cassert>

struct Fields {
    unsigned long sign;
    unsigned long exponent;
    unsigned long fraction;
};
// 按约定的 16 位编码拆字段: 符号 1 位, 指数 5 位, 小数 10 位.
Fields split(unsigned long word) {
    Fields result = {(word >> 15) & 1ul, (word >> 10) & 0x1ful, word & 0x3fful};
    return result;
}
// 每个字段先截取所需位数, 再移到对应位置组合编码.
// 形参 fields 是 const Fields 类型的左值引用, 只读访问所绑定的对象.
unsigned long combine(const Fields& fields) { return ((fields.sign & 1ul) << 15) | ((fields.exponent & 0x1ful) << 10) | (fields.fraction & 0x3fful); }
int main() {
    // 0b1011 1100 0000 0000
    const unsigned long word = 0xbc00ul;
    Fields fields = split(word);
    assert(fields.sign == 1 && fields.exponent == 15 && fields.fraction == 0);
    assert(combine(fields) == word);
}

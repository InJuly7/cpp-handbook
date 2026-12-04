/* demo-meta
{
  "id": "basic.02_operators.checked_narrowing",
  "learned": true,
  "title": "整数收窄前的范围检查",
  "standard": "c++98",
  "section": "02_operators",
  "kind": "language",
  "tags": [
    "operators",
    "checked_narrowing"
  ],
  "knowledge_points": [
    "查询目标类型可表示范围",
    "转换前检查上下界",
    "成功时保存转换结果",
    "失败时保留原有输出值"
  ],
  "prerequisites": [
    "basic.02_operators.conversions",
    "basic.04_functions.reference_parameters"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/implicit_conversion.html"
  ]
}
*/

#include <cassert>
#include <climits>

bool to_small(int input, signed char& output) {
    // 先检查目标类型范围, 通过后才转换并写入 output.
    // signed char 的可表示范围由 SCHAR_MIN 和 SCHAR_MAX 给出.
    if (input < SCHAR_MIN || input > SCHAR_MAX) {
        return false;
    }
    output = static_cast<signed char>(input);
    return true;
}
int main() {
    signed char value = 0;
    bool accepted = to_small(-3, value);
    assert(accepted && value == -3);
    accepted = to_small(SCHAR_MAX, value);
    assert(accepted && value == SCHAR_MAX);
    if (SCHAR_MAX < INT_MAX) {
        int above = SCHAR_MAX;
        ++above;
        accepted = to_small(above, value);
        assert(!accepted && value == SCHAR_MAX);
    }
}

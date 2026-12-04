/* demo-meta
{
  "id": "basic.02_operators.checked_signed_addition",
  "learned": true,
  "title": "有符号加法的边界检查",
  "standard": "c++98",
  "section": "02_operators",
  "kind": "language",
  "tags": [
    "operators",
    "checked_signed_addition"
  ],
  "knowledge_points": [
    "先检查正数相加的上界",
    "先检查负数相加的下界",
    "仅在可表示时执行加法",
    "拒绝溢出时保留输出值"
  ],
  "prerequisites": [
    "basic.02_operators.arithmetic",
    "basic.04_functions.reference_parameters"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/operator_arithmetic.html"
  ]
}
*/

#include <cassert>
#include <climits>

// add_checked 返回 bool; left, right 是 int 值形参, result 是 int 左值引用形参.
bool add_checked(int left, int right, int& result) {
    // 用边界减去 right 来预判溢出, 检查本身保持在 int 范围内.
    if (right > 0 && left > INT_MAX - right) {
        return false;
    }
    if (right < 0 && left < INT_MIN - right) {
        return false;
    }
    // 只有检查通过才计算并保存; 拒绝时 result 保留原值.
    result = left + right;
    return true;
}
int main() {
    int result = 0;
    bool accepted = add_checked(3, 4, result);
    assert(accepted && result == 7);
    accepted = add_checked(INT_MAX, 1, result);
    assert(!accepted && result == 7);
    accepted = add_checked(INT_MIN, -1, result);
    assert(!accepted && result == 7);
    accepted = add_checked(INT_MIN, 0, result);
    assert(accepted && result == INT_MIN);
}

/* demo-meta
{
  "id": "basic.02_operators.checked_signed_addition",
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

bool add_checked(int left, int right, int& result) {
    if (right > 0 && left > INT_MAX - right) { return false; }
    if (right < 0 && left < INT_MIN - right) { return false; }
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

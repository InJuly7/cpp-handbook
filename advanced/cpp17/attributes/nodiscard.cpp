/* demo-meta
{
  "id": "advanced.attributes.nodiscard",
  "learned": true,
  "title": "nodiscard 返回值约定",
  "standard": "c++17",
  "section": "attributes",
  "kind": "language",
  "tags": [
    "attributes",
    "nodiscard"
  ],
  "knowledge_points": [
    "nodiscard 标记返回值",
    " 正常保存调用结果",
    " 用返回值验证状态"
  ],
  "prerequisites": [
    "basic.04_functions.value_parameters"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/attributes/nodiscard.html"
  ]
}
*/

#include <cassert>

[[nodiscard]] int available() { return 3; }
int main() {
    // available(); 丢弃 nodiscard 返回值会触发警告
    int count = available();
    assert(count == 3);
    /*
     * 错误用法, 不执行:
     * 丢弃 nodiscard 返回值会触发警告; 仓库的 -Werror 将警告视为编译错误.
     * GCC 14 开启 -Werror 后的诊断示例:
     * ignoring return value of 'int available()', declared with attribute 'nodiscard' [-Werror=unused-result]
     * available();
     */
}

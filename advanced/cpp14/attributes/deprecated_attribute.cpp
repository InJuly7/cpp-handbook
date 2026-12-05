/* demo-meta
{
  "id": "advanced.attributes.deprecated_attribute",
  "learned": false,
  "title": "deprecated 标记弃用接口",
  "standard": "c++14",
  "section": "attributes",
  "kind": "language",
  "tags": [
    "attributes",
    "deprecated_attribute"
  ],
  "knowledge_points": [
    "deprecated 声明",
    " 附带迁移消息",
    " 使用替代接口"
  ],
  "prerequisites": [
    "basic.04_functions.value_parameters"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/attributes/deprecated.html"
  ]
}
*/

#include <cassert>

[[deprecated("use current_value")]] int old_value() { return 1; }
int current_value() { return 2; }
int main() {
    assert(current_value() == 2);
    /*
     * 错误用法, 不执行:
     * 调用弃用接口会触发警告; 仓库的 -Werror 将警告视为编译错误.
     * GCC 14 开启 -Werror 后的诊断示例:
     * 'int old_value()' is deprecated: use current_value [-Werror=deprecated-declarations]
     * old_value();
     */
}

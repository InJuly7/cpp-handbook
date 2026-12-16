/* demo-meta
{
  "id": "advanced.attributes.deprecated_attribute",
  "learned": true,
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

// C++11 引入 [[...]] 属性说明符语法, C++14 引入 deprecated 属性.
// 定义无参函数 old_value, 返回类型为 int. 属性说明符中的属性名是 deprecated, 属性实参是 "use current_value".
// 该属性将 old_value 标记为已弃用, 消息提示改用 current_value.
[[deprecated("use current_value")]] int old_value() { return 1; }
int current_value() { return 2; }
int main() {
    assert(current_value() == 2);
    /*
     * 错误用法, 不执行:
     * 调用 old_value() 仍然合法. GCC 会发出弃用警告, 仓库的 -Werror 将它视为错误.
     * GCC 14 开启 -Werror 后的诊断示例:
     * 'int old_value()' is deprecated: use current_value [-Werror=deprecated-declarations]
     * old_value();
     */
}

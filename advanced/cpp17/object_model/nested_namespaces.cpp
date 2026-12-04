/* demo-meta
{
  "id": "advanced.object_model.nested_namespaces",
  "learned": false,
  "title": "嵌套命名空间简写",
  "standard": "c++17",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "nested_namespaces"
  ],
  "knowledge_points": [
    "用 :: 定义嵌套命名空间",
    " 限定名调用",
    " 重新打开已有命名空间"
  ],
  "prerequisites": [
    "basic.12_organization.namespaces"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/namespace.html"
  ]
}
*/

#include <cassert>

// app::text 简写两层嵌套命名空间, 再次使用同名定义就是重新打开它.
namespace app::text {
int width() { return 3; }
}  // namespace app::text
namespace app::text {
int height() { return 2; }
}  // namespace app::text
int main() { assert(app::text::width() * app::text::height() == 6); }

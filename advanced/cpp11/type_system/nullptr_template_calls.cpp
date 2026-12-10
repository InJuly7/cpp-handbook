/* demo-meta
{
  "id": "advanced.type_system.nullptr_template_calls",
  "learned": true,
  "title": "模板调用中保留 nullptr 的指针语义",
  "standard": "c++11",
  "section": "type_system",
  "kind": "language",
  "tags": [
    "type_system",
    "nullptr_template_calls"
  ],
  "knowledge_points": [
    "nullptr_t 在模板推导后仍可转换为指针",
    "锁保护封装保持空指针调用",
    "nullptr 可构造空智能指针",
    "整型变量和空指针常量的类型边界"
  ],
  "prerequisites": [
    "advanced.type_system.nullptr",
    "advanced.library.mutex",
    "advanced.library.shared_ptr",
    "advanced.type_system.trailing_return",
    "advanced.metaprogramming.is_same"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/nullptr.html"
  ]
}
*/

#include <cassert>
#include <cstddef>
#include <memory>
#include <mutex>
#include <type_traits>

bool raw_empty(int* value) { return value == nullptr; }
bool shared_empty(std::shared_ptr<int> value) { return !value; }
bool unique_empty(std::unique_ptr<int> value) { return !value; }
template <class Function, class Pointer>
// 尾置返回类型
auto locked(Function function, std::mutex& mutex, Pointer pointer) -> decltype(function(pointer)) {
    std::lock_guard<std::mutex> guard(mutex);
    return function(pointer);
}
int main() {
    std::mutex mutex;
    // 模板推导保留 nullptr_t, 进入包装器后仍可转换为目标接口所需的空指针.
    auto empty = nullptr;
    static_assert(std::is_same<decltype(empty), std::nullptr_t>::value, "nullptr type");
    // 用 raw_empty, mutex 和 empty 调用 locked,
    // 将 Pointer 推导为 std::nullptr_t.
    // Fuction 推导为 bool(*)(int*)
    bool raw = locked(raw_empty, mutex, empty);
    // 用 nullptr 分别调用接收空 shared_ptr 和空 unique_ptr 的封装.
    bool shared = locked(shared_empty, mutex, nullptr);
    bool unique = locked(unique_empty, mutex, nullptr);
    assert(raw && shared && unique);
    /*
     * 错误用法, 不执行:
     * Pointer 被推导为 int, 包装器内的 pointer 变量不是空指针常量, 不能传给 int* 形参.
     * GCC 14 诊断示例:
     * no matching function for call to 'locked(bool (&)(int*), std::mutex&, int)'
     * invalid conversion from 'int' to 'int*' [-fpermissive]
     * locked(raw_empty, mutex, 0);
     */
}

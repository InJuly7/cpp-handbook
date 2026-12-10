/* demo-meta
{
  "id": "advanced.type_system.proxy_snapshot",
  "learned": true,
  "title": "代理对象与显式值快照",
  "standard": "c++11",
  "section": "type_system",
  "kind": "language",
  "tags": [
    "type_system",
    "proxy_snapshot"
  ],
  "knowledge_points": [
    "auto 可保存 vector<bool> 代理",
    "代理写入仍操作原容器",
    "static_cast<bool> 提取独立值",
    "临时容器中的值在语句内完成提取"
  ],
  "prerequisites": [
    "advanced.type_system.auto_deduction",
    "basic.14_containers.vector",
    "advanced.metaprogramming.is_same"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/container/vector_bool/reference.html"
  ]
}
*/

#include <cassert>
#include <type_traits>
#include <vector>

std::vector<bool> flags() { return {true, false}; }
int main() {
    auto storage = flags();
    // auto 保存下标返回的代理类型, 给代理赋值仍会修改原 vector<bool>.
    // 用 storage[0] 的代理对象初始化 proxy.
    // 注意这里必须是 std::vector<bool> 才行, 容器的operator[]返回 std::vector<bool>::reference>
    // 如果是 std::vector<int> 容器的operator[] 返回 int
    auto proxy = storage[0];
    // 显式转 bool 才取得独立值, 同样可在临时容器销毁前取出快照.
    // 将 storage[0] 显式转换为 bool, 用结果推导并初始化 snapshot.
    auto snapshot = static_cast<bool>(storage[0]);
    static_assert(std::is_same<decltype(proxy), std::vector<bool>::reference>::value, "proxy type");
    static_assert(std::is_same<decltype(snapshot), bool>::value, "owned bool");
    proxy = false;
    assert(!storage[0] && snapshot);
    // owned 也是第一个元素的值副本
    auto owned = static_cast<bool>(flags()[0]);
    assert(owned);
    /*
     * 错误用法, 不执行:
     * 代理依赖的临时容器随语句结束销毁, 后续通过 dangling 读写元素会产生未定义行为.
     * 此代码可以编译, 没有标准要求的编译报错.
     * flags() 创建临时容器, 语句结束销毁, dangling是一个悬空引用
     * auto dangling = flags()[0];
     */
}

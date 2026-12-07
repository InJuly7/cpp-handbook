/* demo-meta
{
  "id": "advanced.library.weak_cache",
  "learned": false,
  "title": "弱引用缓存按需复用对象",
  "standard": "c++11",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "weak_cache"
  ],
  "knowledge_points": [
    "缓存用 weak_ptr 保存非拥有关系",
    "有效对象通过 lock 复用",
    "对象释放后同一键重新加载",
    "缓存状态局限于当前实例"
  ],
  "prerequisites": [
    "advanced.library.weak_lock",
    "advanced.library.unordered_containers"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/memory/weak_ptr.html"
  ]
}
*/

#include <cassert>
#include <memory>
#include <unordered_map>

struct Entry {
    int id;
    explicit Entry(int key) : id(key) {}
};
class Cache {
    // 声明缓存映射 entries_, 值类型为观察 const Entry 的 std::weak_ptr.
    std::unordered_map<int, std::weak_ptr<const Entry>> entries_;
    int loads_ = 0;

   public:
    std::shared_ptr<const Entry> load(int id) {
        // 命中存活的弱缓存项就复用对象; 过期时重新加载并更新这个键的弱引用.
        auto result = entries_[id].lock();
        if (!result) {
            result = std::make_shared<const Entry>(id);
            entries_[id] = result;
            ++loads_;
        }
        return result;
    }
    int loads() const { return loads_; }
};
int main() {
    Cache cache;
    auto first = cache.load(7);
    auto second = cache.load(7);
    assert(cache.loads() == 1 && first == second);
    std::weak_ptr<const Entry> previous = first;
    first.reset();
    second.reset();
    assert(previous.expired());
    auto reloaded = cache.load(7);
    assert(cache.loads() == 2 && reloaded->id == 7);
    // 这是单线程缓存, 并发访问需要额外同步.
}

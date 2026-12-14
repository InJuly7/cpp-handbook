/* demo-meta
{
  "id": "advanced.library.weak_cache",
  "learned": true,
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
    // 每个 Cache 各有一张 entries_ 表. 键是 id, 值是观察 const Entry 的弱指针.
    std::unordered_map<int, std::weak_ptr<const Entry>> entries_;
    int loads_ = 0;

   public:
    std::shared_ptr<const Entry> load(int id) {
        // entries_[id] 返回键 id 对应的弱指针的引用.
        // 如果键不存在, 则插入该键, 并将对应的值初始化为空弱指针.
        // 空弱指针或已过期的弱指针调用 lock(), 都返回空的 shared_ptr.
        auto result = entries_[id].lock();
        if (!result) {
            // 创建新的 Entry 对象, 由 result 持有其所有权.
            // 将 result 赋给表中的弱指针, 不增加强引用计数.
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
    assert(first.use_count() == 1);
    // first 还持有编号 7 的对象, 这次 lock() 成功, second 得到同一对象, loads_ 仍为 1.
    auto second = cache.load(7);
    assert(cache.loads() == 1 && first == second && first.use_count() == 2);
    std::weak_ptr<const Entry> previous = first;
    assert(first.use_count() == 2);
    // first 和 second 都放弃所有权后, previous 和表里的弱指针一起过期.
    first.reset();
    second.reset();
    assert(previous.expired() && previous.use_count() == 0);
    // 键 7 还在, 但旧对象已销毁. 再次加载会新建 Entry, loads_ 增至 2.
    auto reloaded = cache.load(7);
    assert(reloaded.use_count() == 1);
    assert(cache.loads() == 2 && reloaded->id == 7);
    // 这是单线程缓存, 并发访问需要额外同步.
}

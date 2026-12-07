/* demo-meta
{
  "id": "advanced.library.const_member_cache",
  "learned": false,
  "title": "互斥量保护 const 成员缓存",
  "standard": "c++11",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "const_member_cache"
  ],
  "knowledge_points": [
    "mutable 允许 const 接口维护缓存",
    "互斥量将值和有效标记作为整体保护",
    "多个调用只完成一次计算",
    "包含 mutex 的默认拷贝和移动受限"
  ],
  "prerequisites": [
    "advanced.library.mutex",
    "basic.18_language_topics.mutable",
    "advanced.concurrency.thread_start_join",
    "advanced.metaprogramming.type_traits"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/thread/mutex.html"
  ]
}
*/

#include <cassert>
#include <mutex>
#include <thread>
#include <type_traits>

class Square {
    int input_;
    // 声明 mutable 互斥量 mutex_; const 成员函数可通过它加锁并更新下方的 mutable 缓存成员.
    mutable std::mutex mutex_;
    mutable bool ready_ = false;
    mutable int cached_ = 0;
    mutable int computations_ = 0;

   public:
    explicit Square(int value) : input_(value) {}
    int value() const {
        std::lock_guard<std::mutex> lock(mutex_);
        // 同一把锁保护 ready_ 和 cached_ 的整体状态, 把首次计算限制为一次.
        if (!ready_) {
            cached_ = input_ * input_;
            ++computations_;
            ready_ = true;
        }
        return cached_;
    }
    int computations() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return computations_;
    }
};
int main() {
    static_assert(!std::is_copy_constructible<Square>::value, "mutex is noncopyable");
    static_assert(!std::is_move_constructible<Square>::value, "mutex is nonmovable");
    const Square square(9);
    int first = 0, second = 0;
    std::thread a([&] { first = square.value(); });
    std::thread b([&] { second = square.value(); });
    a.join();
    b.join();
    assert(first == 81 && second == 81 && square.computations() == 1);
}

/* demo-meta
{
  "id": "advanced.library.const_member_cache",
  "learned": true,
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
    // value() 是 const 成员函数. 给互斥量和缓存相关成员加上 mutable, 允许它加锁并更新缓存.
    mutable std::mutex mutex_;
    mutable bool ready_ = false;
    mutable int cached_ = 0;
    mutable int computations_ = 0;

   public:
    explicit Square(int value) : input_(value) {}
    int value() const {
        // 先锁住 mutex_ 再检查 ready_, 计算和写入结果期间一直持有这把锁.
        std::lock_guard<std::mutex> lock(mutex_);
        // 先拿到锁的线程发现 ready_ 为 false, 算出 9 * 9, 把 81 存入 cached_.
        if (!ready_) {
            cached_ = input_ * input_;
            ++computations_;
            ready_ = true;
        }
        // 后拿到锁的线程看到 ready_ 为 true, 跳过计算, 也返回 81.
        return cached_;
    }
    int computations() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return computations_;
    }
};
int main() {
    // mutex_ 既不能拷贝也不能移动, Square 的隐式拷贝构造和移动构造都不可用.
    static_assert(!std::is_copy_constructible<Square>::value, "mutex is noncopyable");
    static_assert(!std::is_move_constructible<Square>::value, "mutex is nonmovable");
    const Square square(9);
    int first = 0, second = 0;
    // 两个线程按引用访问同一个 square. 谁先拿到锁都只计算一次.
    // 此处 Lambda 没有形参, 可以省略空参数列表 ().
    std::thread a([&] { first = square.value(); });
    std::thread b([&] { second = square.value(); });
    a.join();
    b.join();
    assert(first == 81 && second == 81 && square.computations() == 1);
}

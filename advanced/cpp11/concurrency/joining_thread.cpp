/* demo-meta
{
  "id": "advanced.concurrency.joining_thread",
  "learned": true,
  "title": "RAII 在线程退出路径上完成 join",
  "standard": "c++11",
  "section": "concurrency",
  "kind": "library",
  "tags": [
    "concurrency",
    "joining_thread"
  ],
  "knowledge_points": [
    "析构时结合仍可结合的线程",
    "异常路径先完成线程再离开作用域",
    "绑定右值引用保留原关联, 移动构造转移线程句柄",
    "移动赋值先 join 目标原有的线程, 再接管源线程"
  ],
  "prerequisites": [
    "advanced.concurrency.thread_joinable_states",
    "advanced.concurrency.promise_future",
    "advanced.object_model.move_semantics",
    "advanced.object_model.noexcept",
    "advanced.object_model.defaulted_functions"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/utility/move.html",
    "https://en.cppreference.com/w/cpp/thread/thread/thread.html",
    "https://en.cppreference.com/w/cpp/thread/thread/join.html",
    "https://en.cppreference.com/w/cpp/thread/promise/set_value.html"
  ]
}
*/

#include <cassert>
#include <future>
#include <stdexcept>
#include <thread>
#include <utility>

class JoiningThread {
    std::thread thread_;

   public:
    // 右值引用形参 thread 绑定到传入的线程对象.
    // thread_(std::move(thread)) 移动构造成员 thread_, 接管线程, 不等它执行结束.
    explicit JoiningThread(std::thread&& thread) noexcept : thread_(std::move(thread)) {}
    bool joinable() const noexcept { return thread_.joinable(); }
    std::thread::id get_id() const noexcept { return thread_.get_id(); }

    // 默认的移动构造函数移动成员 thread_, 接管原对象关联的线程.
    JoiningThread(JoiningThread&&) noexcept = default;
    JoiningThread& operator=(JoiningThread&& other) {
        if (this != &other) {
            // 目标对象可能已经关联线程. 先 join 它, 才能把 other.thread_ 移给 thread_.
            if (thread_.joinable()) {
                thread_.join();
                assert(!thread_.joinable());
            }
            thread_ = std::move(other.thread_);
        }
        return *this;
    }
    // 离开作用域时, 析构函数自动等待仍关联的线程结束. 抛出异常时也会执行这一步.
    ~JoiningThread() {
        if (thread_.joinable()) {
            thread_.join();
        }
    }
};
void interrupted(int& result) {
    JoiningThread worker(std::thread([&result] { result = 7; }));
    // 进入 main 的 catch 之前, worker 先析构并等待线程写完 result, 所以后面能读到 7.
    throw std::runtime_error("leave scope");
}
int main() {
    int result = 0;
    bool caught = false;
    try {
        interrupted(result);
    } catch (const std::runtime_error&) {
        caught = true;
    }
    assert(caught);
    assert(result == 7);

    int first = 0, second = 0;
    std::promise<void> allow_write;
    auto permission = allow_write.get_future();
    {
        JoiningThread a(std::thread([&first] { first = 3; }));

        // 创建关联第二个工作线程的 std::thread 对象 thread.
        // permission.wait() 会阻塞当前线程, 直到共享状态就绪, 才能对 second 写入
        // 主线程通过 allow_write.set_value() 使得共享状态就绪
        std::thread thread([&permission, &second] {
            permission.wait();
            second = 5;
        });
        const auto second_id = thread.get_id();

        // ref 是 thread 的别名. 只绑定引用, thread 仍关联第二个线程.
        std::thread&& ref = std::move(thread);
        assert(thread.joinable() && ref.joinable());
        assert(ref.get_id() == second_id && thread.get_id() == second_id);

        // 创建 JoiningThread 对象 source, 成员 thread_ 才接管第二个线程 thread 资源.
        JoiningThread source(std::move(ref));
        assert(!thread.joinable() && !ref.joinable());
        assert(source.get_id() == second_id);

        // 移动构造 b, 由 b.thread_ 接管第二个线程, 线程 ID 保持不变.
        JoiningThread b(std::move(source));
        assert(!source.joinable() && b.joinable());
        assert(b.get_id() == second_id);

        // 调用移动赋值函数
        // 先通过 a.thread_.join() 等待原线程写完 first,
        // 再将 b 关联的线程交给 a.
        a = std::move(b);
        assert(first == 3);
        assert(!b.joinable());
        assert(a.get_id() == second_id);

        // 主线程尚未调用 allow_write.set_value().
        // 第二个线程尚未通过 permission.wait(), 因此还未写入 second, 它仍为 0.
        // 等待共享状态就绪, 即第二个线程还未完成写入 second.
        assert(second == 0);
        // 共享状态就绪, JoiningThread a 析构时, 调用 a.thread_.join() 等待 second 完成写入
        allow_write.set_value();
    }
    // 离开作用域时, a 的析构函数调用 join(), 等第二个线程写完 second.
    assert(second == 5);
}

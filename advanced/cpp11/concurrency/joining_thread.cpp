/* demo-meta
{
  "id": "advanced.concurrency.joining_thread",
  "learned": false,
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
    "移动构造转移线程句柄",
    "移动赋值先处理目标已有线程"
  ],
  "prerequisites": [
    "advanced.concurrency.thread_joinable_states",
    "advanced.object_model.move_semantics",
    "advanced.object_model.noexcept",
    "advanced.object_model.defaulted_functions"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/thread/thread.html"
  ]
}
*/

#include <cassert>
#include <stdexcept>
#include <thread>
#include <utility>

class JoiningThread {
    std::thread thread_;

   public:
    explicit JoiningThread(std::thread&& thread) noexcept : thread_(std::move(thread)) {}
    JoiningThread(JoiningThread&&) noexcept = default;
    JoiningThread& operator=(JoiningThread&& other) {
        if (this != &other) {
            // 移动赋值前先 join 目标已有线程, 再接收源句柄的线程关联.
            if (thread_.joinable()) {
                thread_.join();
            }
            thread_ = std::move(other.thread_);
        }
        return *this;
    }
    // 在 JoiningThread 的析构函数中, 若 thread_ 仍关联线程则调用 join.
    // 异常展开时, 析构同样会等工作线程完成.
    ~JoiningThread() {
        if (thread_.joinable()) {
            thread_.join();
        }
    }
};
void interrupted(int& result) {
    JoiningThread worker(std::thread([&result] { result = 7; }));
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
    assert(caught && result == 7);
    int first = 0, second = 0;
    {
        JoiningThread a(std::thread([&first] { first = 3; }));
        JoiningThread b(std::thread([&second] { second = 5; }));
        a = std::move(b);
    }
    assert(first == 3 && second == 5);
}

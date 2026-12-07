/* demo-meta
{
  "id": "advanced.concurrency.condition_variable_predicate",
  "learned": false,
  "title": "持久条件配合条件变量等待",
  "standard": "c++11",
  "section": "concurrency",
  "kind": "library",
  "tags": [
    "concurrency",
    "condition_variable_predicate"
  ],
  "knowledge_points": [
    "互斥量保护有效标记和数据",
    "谓词处理虚假唤醒",
    "通知早于等待仍可读取条件",
    "通知晚于等待也能正常完成"
  ],
  "prerequisites": [
    "advanced.library.mutex",
    "advanced.concurrency.thread_joinable_states",
    "advanced.type_system.range_for"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/thread/condition_variable.html"
  ]
}
*/

#include <cassert>
#include <condition_variable>
#include <mutex>
#include <thread>

int main() {
    const bool modes[] = {true, false};
    for (bool early : modes) {
        std::mutex mutex;
        // 定义条件变量 changed, 发布方通过它通知等待方.
        std::condition_variable changed;
        bool ready = false;
        int payload = 0, result = 0;
        auto publish = [&] {
            {
                std::lock_guard<std::mutex> lock(mutex);
                payload = 9;
                ready = true;
            }
            changed.notify_one();
        };
        if (early) {
            publish();
        }
        std::thread consumer([&] {
            std::unique_lock<std::mutex> lock(mutex);
            // 持锁检查 ready, 未就绪则原子地解锁并等待; 唤醒后重新加锁检查谓词.
            // 调用 changed.wait, 传入独占锁 lock 和按引用捕获 ready 的等待谓词.
            changed.wait(lock, [&ready] { return ready; });
            result = payload;
        });
        // 发布和等待的实际先后由调度决定, 共享的 ready 条件可应对两种顺序.
        if (!early) {
            publish();
        }
        consumer.join();
        assert(result == 9);
    }
}

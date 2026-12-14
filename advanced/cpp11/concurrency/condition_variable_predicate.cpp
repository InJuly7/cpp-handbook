/* demo-meta
{
  "id": "advanced.concurrency.condition_variable_predicate",
  "learned": true,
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
    "advanced.concurrency.thread_start_join"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/thread/condition_variable.html",
    "https://en.cppreference.com/w/cpp/thread/condition_variable/wait.html",
    "https://en.cppreference.com/w/cpp/thread/condition_variable/notify_one.html"
  ]
}
*/

#include <cassert>
#include <condition_variable>
#include <mutex>
#include <thread>

int main() {
    // 第一轮, 主线程先发布数据并通知, 再创建 consumer.
    {
        std::mutex mutex;
        // 定义条件变量 changed, 主线程通过它通知等待线程..
        std::condition_variable changed;
        bool ready = false;
        int payload = 0, result = 0;

        auto publish = [&] {
            {
                // 用同一把锁保护 payload 和 ready. 先写入 9, 再把 ready 设为 true.
                std::lock_guard<std::mutex> lock(mutex);
                payload = 9;
                ready = true;
            }
            // 解锁后调用 changed.notify_one().
            changed.notify_one();
        };

        // 此时还没有等待线程, 通知不会被保存, 但 ready 会保持为 true.
        publish();
        assert(payload == 9);
        assert(ready);

        std::thread consumer([&] {
            std::unique_lock<std::mutex> lock(mutex);
            // 调用 changed.wait, 传入锁 lock 和按引用捕获 ready 的 Lambda 谓词.
            // 第一次检查 ready 就是 true, wait 直接返回, consumer 不会阻塞在这里.
            assert(ready);
            changed.wait(lock, [&ready] { return ready; });
            // 检查是否占有锁定的互斥体
            assert(lock.owns_lock());
            result = payload;
        });

        // 主线程等待 consumer 执行结束, 再读取 result.
        consumer.join();
        assert(result == 9);
    }

    // 第二轮, 主线程先创建 consumer, 再发布数据并通知.
    {
        std::mutex mutex;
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

        std::thread consumer([&] {
            std::unique_lock<std::mutex> lock(mutex);
            // 如果 ready 为 false, wait 原子地解锁并进入等待.
            // 醒来后重新加锁并检查 ready.
            // 即使虚假唤醒, ready 为 false 就继续等.
            changed.wait(lock, [&ready] { return ready; });
            assert(lock.owns_lock());
            assert(ready);
            result = payload;
        });

        // 如果 consumer 已经在等待, notify_one() 会唤醒它.
        // 如果 consumer 还没检查 ready, 它第一次检查时就会读到 true.
        publish();

        consumer.join();
        assert(result == 9);
    }
}

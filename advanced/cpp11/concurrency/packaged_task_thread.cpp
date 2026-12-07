/* demo-meta
{
  "id": "advanced.concurrency.packaged_task_thread",
  "learned": false,
  "title": "packaged_task 传递线程计算结果",
  "standard": "c++11",
  "section": "concurrency",
  "kind": "library",
  "tags": [
    "concurrency",
    "packaged_task_thread"
  ],
  "knowledge_points": [
    "packaged_task 保存可调用对象与共享状态",
    "get_future 取得结果通道",
    "移动任务进入 thread",
    "先 join 再读取可能抛出的任务结果"
  ],
  "prerequisites": [
    "advanced.concurrency.future_results",
    "advanced.concurrency.thread_joinable_states",
    "advanced.concurrency.joining_thread"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/thread/packaged_task.html"
  ]
}
*/

#include <cassert>
#include <future>
#include <thread>
#include <utility>

int main() {
    // packaged_task 把函数结果或异常写入共享状态, future 从另一端读取.
    // 定义签名为 int(int) 的 std::packaged_task 对象 task, 用平方 Lambda 初始化它.
    std::packaged_task<int(int)> task([](int value) { return value * value; });
    auto result = task.get_future();
    // 构造线程句柄 worker, 将 task 移入线程并传入实参 6.
    std::thread worker(std::move(task), 6);
    // 先处理线程句柄, 再调用可能重抛任务异常的 get.
    worker.join();
    int value = result.get();
    assert(value == 36 && !worker.joinable());
}

/* demo-meta
{
  "id": "advanced.concurrency.packaged_task_thread",
  "learned": true,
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
    "advanced.concurrency.thread_joinable_states"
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
    // int(int) 表示接收一个 int, 返回一个 int. task 先保存求平方的 Lambda, 此时还没计算.
    std::packaged_task<int(int)> task([](int value) { return value * value; });
    // 在移走 task 之前调用 get_future(), 取得以后用来读取结果或异常的 result.
    auto result = task.get_future();
    // 把 task 移入新线程, 调用时传入 6. 任务把 6 * 6 的结果 36 写入共享状态.
    std::thread worker(std::move(task), 6);
    // 先 join 再取结果. 即使 get() 重新抛出任务异常, worker 也已经不再关联线程.
    worker.join();
    int value = result.get();
    assert(value == 36 && !worker.joinable());
}

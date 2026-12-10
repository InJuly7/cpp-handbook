/* demo-meta
{
  "id": "advanced.concurrency.thread_start_join",
  "learned": true,
  "title": "启动线程与 join",
  "standard": "c++11",
  "section": "concurrency",
  "kind": "library",
  "tags": [
    "concurrency",
    "thread"
  ],
  "knowledge_points": [
    "thread 从函数和实参启动线程",
    "join 等待线程完成",
    "join 返回后可读取线程写入的结果"
  ],
  "prerequisites": [
    "basic.04_functions.function_pointer",
    "basic.06_pointers.address_dereference"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/thread/thread/thread.html",
    "https://en.cppreference.com/w/cpp/thread/thread/join.html"
  ]
}
*/

#include <cassert>
#include <thread>

void write_result(int input, int* output) {
    *output = input * 2;
}

int main() {
    int result = 0;
    // 创建线程对象 worker, 新线程自动调用 write_result(4, &result).
    std::thread worker(write_result, 4, &result);
    // 调用 worker.join() 等待该线程结束, 随后读取它写入的 result.
    worker.join();
    assert(result == 8);
}

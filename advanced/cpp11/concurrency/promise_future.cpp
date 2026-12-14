/* demo-meta
{
  "id": "advanced.concurrency.promise_future",
  "learned": true,
  "title": "promise 设置 future 的结果",
  "standard": "c++11",
  "section": "concurrency",
  "kind": "library",
  "tags": [
    "concurrency",
    "promise"
  ],
  "knowledge_points": [
    "get_future 取得接收端",
    "set_value 使共享状态就绪",
    "future 的 get 取走结果并释放关联"
  ],
  "prerequisites": [
    "basic.10_templates.class_template"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/thread/promise/get_future.html",
    "https://en.cppreference.com/w/cpp/thread/promise/set_value.html",
    "https://en.cppreference.com/w/cpp/thread/future/get.html"
  ]
}
*/

#include <cassert>
#include <future>

int main() {
    std::promise<int> producer;
    // producer 负责写入一个 int. 调用 get_future() 得到读取同一个结果的 consumer.
    std::future<int> consumer = producer.get_future();
    // 这时 producer 还没写入结果, 但 consumer 已关联共享状态, 所以 valid() 为 true.
    assert(consumer.valid());

    // producer.set_value(7) 写入 7, 并把共享状态标记为就绪.
    producer.set_value(7);
    // consumer.get() 取出 7 后解除关联, 再查 valid() 得到 false.
    int result = consumer.get();
    assert(result == 7 && !consumer.valid());
}

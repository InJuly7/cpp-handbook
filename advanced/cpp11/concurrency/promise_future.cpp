/* demo-meta
{
  "id": "advanced.concurrency.promise_future",
  "learned": false,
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
    // 调用 producer.get_future(), 用接收同一共享状态的 future 初始化 consumer.
    std::future<int> consumer = producer.get_future();
    assert(consumer.valid());

    // 调用 producer.set_value(7) 设置结果. 共享状态就绪后, get 取出 7.
    producer.set_value(7);
    int result = consumer.get();
    assert(result == 7 && !consumer.valid());
}

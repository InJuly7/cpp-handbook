/* demo-meta
{
  "id": "advanced.object_model.thread_local",
  "learned": false,
  "title": "thread_local 线程独立状态",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "thread_local"
  ],
  "knowledge_points": [
    "每个线程单独初始化",
    " 线程内状态跨调用保留",
    " join 后验证线程间隔离"
  ],
  "prerequisites": [
    "advanced.lambdas.lambda_captures",
    "basic.12_organization.static_local"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/storage_duration.html"
  ]
}
*/

#include <cassert>
#include <thread>

// 每个线程各有一份 counter, 子线程从自己的初值 0 开始.
thread_local int counter = 0;
int main() {
    counter = 7;
    int child_value = 0;
    std::thread child([&child_value]() {
        assert(counter == 0);
        counter = 3;
        child_value = counter;
    });
    child.join();
    assert(child_value == 3 && counter == 7);
}

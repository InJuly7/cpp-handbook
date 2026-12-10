/* demo-meta
{
  "id": "advanced.object_model.thread_local",
  "learned": true,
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
    "basic.12_organization.static_local",
    "advanced.concurrency.thread_start_join"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/storage_duration.html"
  ]
}
*/

#include <cassert>
#include <thread>

// 定义具有线程存储期的 int 变量 counter, 用 0 初始化每个线程中的实例.
thread_local int counter = 0;
int main() {
    // 主线程修改为 7, 子线程还是 0
    counter = 7;
    int child_value = 0;
    // Lambda 基本形式: [捕获列表](参数列表) { 函数体 }
    // Lambda 表达式生成一个闭包对象, 是一个可调用对象, 通过 operator() 调用.
    // 没有形参,返回值void
    auto task = [&child_value]() {
        assert(counter == 0);
        counter = 3;
        child_value = counter;
    };

    std::thread child(task);
    child.join();
    assert(child_value == 3 && counter == 7);
    // task_ 接收 n 和指向主线程结果变量的指针 value, 返回类型为 void.
    auto task_ = [](int n, int* value) {
        assert(counter == 0);
        counter = n;
        *value = counter + 1;
    };
    int n = 10;
    int value = 0;
    std::thread child_(task_, n, &value);
    child_.join();
    assert(value == 11 && counter == 7);
}

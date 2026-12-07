# 线程, 同步与异步结果

[返回总目录](../CPP_WORDING.md) | [通用名称约定](naming.md)

## thread, join, mutex, 作用域锁

```cpp
// 定义 int 变量 variable, 用 0 初始化它.
int variable = 0;
// 定义 thread 对象 object_1, 传入按引用捕获 variable 的 Lambda 任务.
std::thread object_1([&variable] { variable = 7; });
// 调用线程对象 object_1 的 join 成员函数, 等待线程结束.
object_1.join();
std::mutex object_2;
{
    // 定义 lock_guard<mutex> 对象 object_3, 用互斥量 object_2 初始化它.
    std::lock_guard<std::mutex> object_3(object_2);
    variable += 1;
}
```

## 原子操作与条件变量

```cpp
// 定义 atomic<int> 原子对象 object_1, 用 0 初始化它; 调用 fetch_add(1) 执行原子加法.
std::atomic<int> object_1(0);
object_1.fetch_add(1);
// 调用 object_1.load() 作原子读取, 用返回值初始化 int 变量 variable_1.
int variable_1 = object_1.load();
// 调用 object_1.store(3), 原子地写入值 3.
object_1.store(3);
// 定义互斥量 object_2, 条件变量 object_3, bool 变量 variable_2 和 unique_lock 对象 object_4.
std::mutex object_2;
std::condition_variable object_3;
bool variable_2 = true;
std::unique_lock<std::mutex> object_4(object_2);
// 调用 object_3.wait, 传入锁 object_4 和按引用捕获 variable_2 的 Lambda 谓词.
object_3.wait(object_4, [&variable_2] { return variable_2; });
```

## async, future, promise, shared_future, packaged_task

```cpp
// 调用 async, 指定 launch::async 异步策略, 用返回的 future 初始化 object_1.
auto object_1 = std::async(std::launch::async, [] { return 7; });
// 调用 object_1.get(), 用异步结果初始化 int 变量 variable_1.
int variable_1 = object_1.get();
// 定义 promise<int> 对象 object_2, 调用 get_future(), 初始化 future 对象 object_3.
std::promise<int> object_2;
auto object_3 = object_2.get_future();
// 调用 object_2.set_value(3), 设置异步结果.
object_2.set_value(3);
// 调用 object_3.share(), 用返回值初始化 shared_future<int> 对象 object_4.
std::shared_future<int> object_4 = object_3.share();
// 调用 object_4.get(), 分别用返回值初始化 variable_2 和 variable_3.
int variable_2 = object_4.get();
int variable_3 = object_4.get();
// 定义 packaged_task<int()> 对象 object_5, 用返回 5 的 Lambda 任务初始化它.
std::packaged_task<int()> object_5([] { return 5; });
// 调用 object_5.get_future(), 用返回的 future 初始化 object_6.
auto object_6 = object_5.get_future();
// 调用 packaged_task 对象 object_5 的函数调用运算符.
object_5();
// 调用 async, 指定 launch::deferred 延迟策略, 传入返回 9 的 Lambda 任务.
auto object_7 = std::async(std::launch::deferred, [] { return 9; });
```

## 线程句柄与等待状态

```cpp
std::thread object_1([] {});
// 查询线程句柄 object_1 是否关联线程.
bool variable_1 = object_1.joinable();
// 调用 object_1.detach(), 分离所关联的线程.
object_1.detach();
auto object_2 = std::async(std::launch::deferred, [] { return 7; });
// 对 object_2 发起超时为零秒的等待, 将返回状态与 future_status::deferred 比较.
bool variable_2 = object_2.wait_for(std::chrono::seconds(0)) == std::future_status::deferred;
```

# 线程, 同步与异步结果

[返回总目录](../CPP_WORDING.md) · [通用名称约定](naming.md)

## thread, join, mutex, 作用域锁

```cpp
// 定义结果对象 variable, 在线程结束并同步后再读取.
int variable = 0;
// 创建线程执行任务. C++11 起.
std::thread object_1([&variable] { variable = 7; });
// join 等待线程结束并完成同步, 再读取 variable.
// joinable 表示句柄仍可结合, 不等同于"线程还在运行".
object_1.join();
std::mutex object_2;
{
    // 互斥量保护共享状态; lock_guard 构造时加锁, 离开作用域时自动解锁.
    std::lock_guard<std::mutex> object_3(object_2);
    variable += 1;
}
```

## 原子操作与条件变量

```cpp
// 原子计数器; fetch_add 将读取, 计算, 写回合为一次原子读改写. C++11 起.
std::atomic<int> object_1(0);
object_1.fetch_add(1);
// load 读取普通数值快照; 不拷贝 atomic 对象本身.
int variable_1 = object_1.load();
// store 发布一个新值; 多次独立原子操作不会自动组成一个整体事务.
object_1.store(3);
// 条件变量的等待配合共享谓词, 应对通知先后和虚假唤醒.
std::mutex object_2;
std::condition_variable object_3;
bool variable_2 = true;
std::unique_lock<std::mutex> object_4(object_2);
// 持锁检查谓词; 为 false 时解锁并等待, 唤醒后重新加锁检查.
object_3.wait(object_4, [&variable_2] { return variable_2; });
```

## async, future, promise, shared_future, packaged_task

```cpp
// async 使用显式异步策略启动任务; future 接收异步结果. C++11 起.
auto object_1 = std::async(std::launch::async, [] { return 7; });
// get 取得结果, 也会重抛任务保存的异常; 普通 future 的结果只能取得一次.
int variable_1 = object_1.get();
// promise 是结果生产端, future 是结果接收端.
std::promise<int> object_2;
auto object_3 = object_2.get_future();
object_2.set_value(3);
// share 转为 shared_future, 其副本可重复读取同一共享状态.
std::shared_future<int> object_4 = object_3.share();
int variable_2 = object_4.get();
int variable_3 = object_4.get();
// packaged_task 将可调用对象与结果共享状态封装在一起.
std::packaged_task<int()> object_5([] { return 5; });
auto object_6 = object_5.get_future();
// 调用任务对象会执行任务, 将结果写入共享状态.
object_5();
// deferred 策略延迟执行; 非定时等待或 get 时才在等待方执行任务.
auto object_7 = std::async(std::launch::deferred, [] { return 9; });
```

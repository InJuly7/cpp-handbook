# 异常与错误处理

[返回总目录](../CPP_WORDING.md) · [通用名称约定](naming.md)

## try, throw, catch, 重抛, 栈展开

```cpp
// 定义异常处理函数, 在函数体内抛出并捕获异常.
void function_1() {
    int variable = 0;
    try {
        // 抛出异常, 将控制流转交给匹配的处理器.
        throw std::runtime_error("failed");
    } catch (const std::exception& parameter) {
        // 按 const 引用捕获异常, 通过 what() 读取错误信息.
        variable = parameter.what()[0] != '\0';
    }
}
// 重抛当前异常用 throw;, 保留原异常对象与动态类型.
void function_2() {
    try { throw std::runtime_error("failed"); }
    catch (const std::exception&) { throw; }
}
// 异常传播时, 已构造的自动对象在栈展开过程中析构, 资源守卫据此清理资源.
```

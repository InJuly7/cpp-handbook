# 异常与错误处理

[返回总目录](../CPP_WORDING.md) | [通用名称约定](naming.md)

## try, throw, catch 与重抛

```cpp
// 定义异常处理函数, 在函数体内抛出并捕获异常.
void function_1() {
    int variable = 0;
    try {
        // 用 throw 表达式抛出 std::runtime_error 异常对象.
        throw std::runtime_error("failed");
    } catch (const std::exception& parameter) {
        // catch 异常声明中的 parameter 是 const std::exception 左值引用.
        variable = parameter.what()[0] != '\0';
    }
}
// 定义函数 function_2, 在 catch 处理器中用 throw; 重抛当前异常.
void function_2() {
    try { throw std::runtime_error("failed"); }
    catch (const std::exception&) { throw; }
}
```

# 属性, 成员指针与其他语言专题

[返回总目录](../CPP_WORDING.md) | [通用名称约定](naming.md)

## 标准属性: deprecated, maybe_unused, nodiscard

```cpp
// 声明无参函数 function_1, 返回类型为 int. 属性说明符中的属性名是 deprecated, 属性实参是 "use current".
[[deprecated("use current")]] int function_1();
// 定义 int 变量 variable, 添加 maybe_unused 属性.
[[maybe_unused]] int variable = 0;
// 定义函数 function_2, 添加 nodiscard 属性.
[[nodiscard]] int function_2() { return 0; }
```

## union, 位域, 成员指针, 对象表示

```cpp
// 定义联合体 Type_1, 声明 int 成员 member_1 和 double 成员 member_2.
union Type_1 { int member_1; double member_2; };
Type_1 object_1;
object_1.member_1 = 3;
// 定义结构体 Type_2, 声明宽度为 1 位的 unsigned int 位域 member_3.
struct Type_2 { unsigned int member_3 : 1; };
struct Type_3 { int member_4; int member_5; };
// 定义指向 Type_3 的 int 数据成员的成员指针 pointer_1, 用 &Type_3::member_4 初始化它.
int Type_3::* pointer_1 = &Type_3::member_4;
Type_3 object_2 = {1, 2};
// 用 .* 将成员指针 pointer_1 应用于 object_2, 将 3 赋给所指定的成员.
object_2.*pointer_1 = 3;
// 定义 unsigned char 数组 array; 调用 memcpy, 将 object_2 的对象表示复制到 array.
unsigned char array[sizeof(object_2)];
std::memcpy(array, &object_2, sizeof(object_2));
// 定义指向 const int 的 pointer_2; 用 const_cast 转换为 int* 以初始化 pointer_3.
const int* pointer_2 = &object_2.member_4;
int* pointer_3 = const_cast<int*>(pointer_2);
// 解引用 pointer_3, 将 5 赋给所指对象.
*pointer_3 = 5;
```

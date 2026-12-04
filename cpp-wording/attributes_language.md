# 属性, 成员指针与其他语言专题

[返回总目录](../CPP_WORDING.md) · [通用名称约定](naming.md)

## 标准属性: deprecated, maybe_unused, nodiscard

```cpp
// deprecated 标记不推荐继续使用的接口, 可附迁移提示. C++14 起.
[[deprecated("use current")]] int function_1();
// maybe_unused 表示可能有意不使用该实体. C++17 起.
[[maybe_unused]] int variable = 0;
// nodiscard 提醒调用者处理返回值. C++17 起.
[[nodiscard]] int function_2() { return 0; }
```

## union, 位域, 成员指针, 对象表示

```cpp
// 联合体成员共享存储; 这里只读取当前活动成员.
union Type_1 { int member_1; double member_2; };
Type_1 object_1;
object_1.member_1 = 3;
// 位域指定字段位数, 不据此断言平台存储布局.
struct Type_2 { unsigned int member_3 : 1; };
struct Type_3 { int member_4; int member_5; };
// 数据成员指针指明 Type_3 中的哪个 int 成员, 不指向某个具体对象.
int Type_3::* pointer_1 = &Type_3::member_4;
Type_3 object_2 = {1, 2};
// .* 将成员指针应用到对象; 指针形式使用 ->*.
object_2.*pointer_1 = 3;
// 以 unsigned char 缓冲区保存可平凡复制对象的对象表示.
unsigned char array[sizeof(object_2)];
std::memcpy(array, &object_2, sizeof(object_2));
// const_cast 移除访问路径上的 const; 只有原对象可变时才可通过结果修改.
const int* pointer_2 = &object_2.member_4;
int* pointer_3 = const_cast<int*>(pointer_2);
*pointer_3 = 5;
```

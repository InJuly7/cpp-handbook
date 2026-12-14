/* demo-meta
{
  "id": "advanced.library.shared_from_this",
  "learned": true,
  "title": "从成员函数共享已有所有权",
  "standard": "c++11",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "shared_from_this"
  ],
  "knowledge_points": [
    "公开继承 enable_shared_from_this",
    "工厂在成员调用前建立共享所有权",
    "shared_from_this 复用同一所有权组",
    "容器持有共享指针延长生命周期",
    "用 weak_ptr 观察强引用计数归零"
  ],
  "prerequisites": [
    "advanced.library.shared_ptr",
    "basic.09_inheritance.base_class",
    "advanced.type_system.auto_deduction"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/memory/enable_shared_from_this.html",
    "https://en.cppreference.com/w/cpp/memory/shared_ptr/owner_before.html",
    "https://en.cppreference.com/w/cpp/memory/weak_ptr/use_count.html"
  ]
}
*/

#include <cassert>
#include <memory>
#include <vector>

// 定义 Task, 公开继承 std::enable_shared_from_this<Task>, 使用 shared_from_this() 基类成员函数.
class Task : public std::enable_shared_from_this<Task> {
    int& deleted_;
    explicit Task(int& deleted) : deleted_(deleted) {}

   public:
    static std::shared_ptr<Task> create(int& deleted) { return std::shared_ptr<Task>(new Task(deleted)); }
    ~Task() { ++deleted_; }
    // shared_from_this() 返回与 task 共享所有权的 shared_ptr, retain 把它放进 tasks.
    // 若直接用 this 构造新的 shared_ptr, 两组拥有者会分别尝试删除同一个对象.
    void retain(std::vector<std::shared_ptr<Task>>& tasks) { tasks.push_back(shared_from_this()); }
    int value() const { return 8; }
};
int main() {
    int deleted = 0;
    std::vector<std::shared_ptr<Task>> tasks;
    // create 是静态成员函数, 无须创建 Task 实例即可调用.
    // 调用 Task::create(deleted), 用返回的 shared_ptr<Task> 初始化 task.
    auto task = Task::create(deleted);
    // 用 task 初始化弱指针 observer, 观察同一个控制块, 不增加强引用计数.
    std::weak_ptr<Task> observer = task;
    assert(task.use_count() == 1);

    // create 内部构造 shared_ptr 时已建立控制块.
    // retain 内部调用 shared_from_this(), 复用已有的控制块.
    task->retain(tasks);
    assert(task.use_count() == 2);

    // owner_before 比较所有权组的顺序. 这里 task 和 tasks[0] 双向比较均为 false.
    // 两者的所有权等价, 它们共享同一个控制块.
    assert(!task.owner_before(tasks[0]) && !tasks[0].owner_before(task));

    task.reset();
    // task 已为空, 它的 use_count() 返回 0. 原控制块仍有一个拥有者 tasks[0].
    assert(task.use_count() == 0);
    assert(tasks[0].use_count() == 1);
    assert(observer.use_count() == 1);
    // tasks[0] 仍持有这个 Task, 所以还能调用 value() 读到 8.
    assert(deleted == 0 && tasks[0]->value() == 8);

    // 移除最后一个拥有者 tasks[0] 时才析构 Task, deleted 从 0 变成 1.
    tasks.clear();
    // 容器已空, 通过 observer 确认原控制块的强引用计数归零.
    assert(observer.use_count() == 0);
    assert(deleted == 1);
}

/* demo-meta
{
  "id": "advanced.library.shared_from_this",
  "learned": false,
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
    "容器持有共享指针延长生命周期"
  ],
  "prerequisites": [
    "advanced.library.shared_ptr",
    "basic.09_inheritance.base_class",
    "advanced.type_system.auto_deduction"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/memory/enable_shared_from_this.html"
  ]
}
*/

#include <cassert>
#include <memory>
#include <vector>

// 定义 Task, 公开继承 std::enable_shared_from_this<Task>.
class Task : public std::enable_shared_from_this<Task> {
    int& deleted_;
    explicit Task(int& deleted) : deleted_(deleted) {}

   public:
    static std::shared_ptr<Task> create(int& deleted) { return std::shared_ptr<Task>(new Task(deleted)); }
    ~Task() { ++deleted_; }
    // 共享所有权已经由 create 建立, shared_from_this 复用这一组所有权.
    // 调用 shared_from_this() 取得参与现有所有权组的 shared_ptr, 将它存入 tasks.
    void retain(std::vector<std::shared_ptr<Task>>& tasks) { tasks.push_back(shared_from_this()); }
    int value() const { return 8; }
};
int main() {
    int deleted = 0;
    std::vector<std::shared_ptr<Task>> tasks;
    auto task = Task::create(deleted);
    task->retain(tasks);
    assert(!task.owner_before(tasks[0]) && !tasks[0].owner_before(task));
    task.reset();
    assert(deleted == 0 && tasks[0]->value() == 8);
    tasks.clear();
    assert(deleted == 1);
    // 从 this 重新构造独立 shared_ptr 会建立另一组所有权.
}

#pragma once // 头文件自满足原则，避免重复包含
#include <string>

namespace adas
{ // 组织代码，避免命名冲突（文档指定）

    // 车辆姿态：坐标(x,y) + 朝向(heading)
    struct Pose
    {
        int x;        // 水平坐标（EW方向）
        int y;        // 垂直坐标（NS方向）
        char heading; // 朝向（N/S/E/W）
    };

    // 重载==运算符，用于测试用例断言（文档测试用例需）
    inline bool operator==(const Pose &lhs, const Pose &rhs)
    {
        return lhs.x == rhs.x && lhs.y == rhs.y && lhs.heading == rhs.heading;
    }

} // namespace adas

namespace adas
{

    class Executor
    {
    public:
        // 静态工厂方法：创建Executor实例（文档推荐，避免暴露子类）
        static Executor *NewExecutor(const Pose &pose = {0, 0, 'N'}) noexcept;

    public:
        // 默认构造/虚析构（抽象类析构必须为虚函数，避免内存泄漏）
        Executor() = default;
        virtual ~Executor() = default;

        // 禁用拷贝/赋值（文档要求，避免浅拷贝）
        Executor(const Executor &) = delete;
        Executor &operator=(const Executor &) = delete;

    public:
        // 纯虚函数：查询当前姿态（子类必须实现）
        virtual Pose Query() const noexcept = 0;
        // 纯虚函数：执行指令序列（如"MMLR"，子类必须实现）
        virtual void Execute(const std::string &commands) noexcept = 0;
    };

} // namespace adas
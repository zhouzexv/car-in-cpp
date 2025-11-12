#include "ExecutorImpl.hpp"
#include <new> // 用于std::nothrow（文档推荐：内存分配不抛异常）

namespace adas
{

    // 1. 实现父类静态工厂方法：创建ExecutorImpl实例
    Executor *Executor::NewExecutor(const Pose &pose) noexcept
    {
        // 使用std::nothrow：分配失败返回nullptr，不抛异常
        return new (std::nothrow) ExecutorImpl(pose);
    }

    // 2. 构造函数：初始化姿态（成员初始化列表，文档修复测试失败的关键）
    ExecutorImpl::ExecutorImpl(const Pose &pose) noexcept : pose_(pose) {}

    // 3. 实现Query：返回当前姿态
    Pose ExecutorImpl::Query() const noexcept
    {
        return pose_;
    }

    // 4. 实现Execute：解析并执行指令序列
    void ExecutorImpl::Execute(const std::string &commands) noexcept
    {
        for (char cmd : commands)
        { // 遍历每个指令（M/L/R）
            switch (cmd)
            {
            case 'M': // 处理前进指令
                if (pose_.heading == 'E')
                    pose_.x++;
                else if (pose_.heading == 'W')
                    pose_.x--;
                else if (pose_.heading == 'N')
                    pose_.y++;
                else if (pose_.heading == 'S')
                    pose_.y--;
                break;

            case 'L': // 处理左转指令
                if (pose_.heading == 'E')
                    pose_.heading = 'N';
                else if (pose_.heading == 'N')
                    pose_.heading = 'W';
                else if (pose_.heading == 'W')
                    pose_.heading = 'S';
                else if (pose_.heading == 'S')
                    pose_.heading = 'E';
                break;

            case 'R': // 处理右转指令
                if (pose_.heading == 'E')
                    pose_.heading = 'S';
                else if (pose_.heading == 'S')
                    pose_.heading = 'W';
                else if (pose_.heading == 'W')
                    pose_.heading = 'N';
                else if (pose_.heading == 'N')
                    pose_.heading = 'E';
                break;

            default: // 文档约定无非法指令，无需处理
                break;
            }
        }
    }

} // namespace adas
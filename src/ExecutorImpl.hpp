#pragma once
#include "Executor.hpp"

namespace adas
{

    // Executor的具体实现类（文档要求：隐藏实现细节，PIMPL思想）
    class ExecutorImpl : public Executor
    {
    public:
        // 构造函数：接收Pose初始化（explicit避免隐式转换）
        explicit ExecutorImpl(const Pose &pose) noexcept;
        ~ExecutorImpl() noexcept = default; // 析构默认，父类已为虚析构

        // 禁用拷贝/赋值（与父类一致）
        ExecutorImpl(const ExecutorImpl &) = delete;
        ExecutorImpl &operator=(const ExecutorImpl &) = delete;

    public:
        // 重写父类纯虚函数
        Pose Query() const noexcept override;
        void Execute(const std::string &commands) noexcept override;

    private:
        Pose pose_; // 私有成员：存储当前姿态（文档要求：数据成员放子类）
    };

} // namespace adas
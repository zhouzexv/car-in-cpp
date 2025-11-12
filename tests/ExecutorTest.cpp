#include <gtest/gtest.h>
#include <memory> // 智能指针，避免内存泄漏
#include "Executor.hpp"

using namespace adas;

// 测试1：指定初始化姿态，无指令时返回正确姿态
TEST(ExecutorTest, should_return_init_pose_when_without_command)
{
    // Given：创建指定姿态(2, 3, 'W')的Executor
    std::unique_ptr<Executor> executor(Executor::NewExecutor({2, 3, 'W'}));

    // When：无指令执行

    // Then：断言姿态与预期一致
    const Pose target{2, 3, 'W'};
    ASSERT_EQ(target, executor->Query());
}

// 测试2：未指定初始化姿态，默认返回(0,0,'N')
TEST(ExecutorTest, should_return_default_pose_when_without_init)
{
    // Given：创建默认姿态的Executor
    std::unique_ptr<Executor> executor(Executor::NewExecutor());

    // When：无指令执行

    // Then：断言姿态为默认值
    const Pose target{0, 0, 'N'};
    ASSERT_EQ(target, executor->Query());
}

// 测试3：朝向E，执行M→x+1
TEST(ExecutorTest, should_return_x_plus_1_given_M_and_facing_E)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));
    executor->Execute("M"); // When：执行M指令
    const Pose target{1, 0, 'E'};
    ASSERT_EQ(target, executor->Query());
}

// 测试4：朝向W，执行M→x-1
TEST(ExecutorTest, should_return_x_minus_1_given_M_and_facing_W)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'W'}));
    executor->Execute("M");
    const Pose target{-1, 0, 'W'};
    ASSERT_EQ(target, executor->Query());
}

// 测试5：朝向N，执行M→y+1
TEST(ExecutorTest, should_return_y_plus_1_given_M_and_facing_N)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'N'}));
    executor->Execute("M");
    const Pose target{0, 1, 'N'};
    ASSERT_EQ(target, executor->Query());
}

// 测试6：朝向S，执行M→y-1
TEST(ExecutorTest, should_return_y_minus_1_given_M_and_facing_S)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'S'}));
    executor->Execute("M");
    const Pose target{0, -1, 'S'};
    ASSERT_EQ(target, executor->Query());
}

// 测试7：朝向E，执行L→N
TEST(ExecutorTest, should_return_facing_N_given_L_and_facing_E)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));
    executor->Execute("L");
    const Pose target{0, 0, 'N'};
    ASSERT_EQ(target, executor->Query());
}

// 测试8：朝向N，执行L→W
TEST(ExecutorTest, should_return_facing_W_given_L_and_facing_N)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'N'}));
    executor->Execute("L");
    const Pose target{0, 0, 'W'};
    ASSERT_EQ(target, executor->Query());
}

// 测试9：朝向W，执行L→S
TEST(ExecutorTest, should_return_facing_S_given_L_and_facing_W)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'W'}));
    executor->Execute("L");
    const Pose target{0, 0, 'S'};
    ASSERT_EQ(target, executor->Query());
}

// 测试10：朝向S，执行L→E
TEST(ExecutorTest, should_return_facing_E_given_L_and_facing_S)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'S'}));
    executor->Execute("L");
    const Pose target{0, 0, 'E'};
    ASSERT_EQ(target, executor->Query());
}

// 测试11：朝向E，执行R→S
TEST(ExecutorTest, should_return_facing_S_given_R_and_facing_E)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));
    executor->Execute("R");
    const Pose target{0, 0, 'S'};
    ASSERT_EQ(target, executor->Query());
}

// 测试12：朝向S，执行R→W
TEST(ExecutorTest, should_return_facing_W_given_R_and_facing_S)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'S'}));
    executor->Execute("R");
    const Pose target{0, 0, 'W'};
    ASSERT_EQ(target, executor->Query());
}

// 测试13：朝向W，执行R→N
TEST(ExecutorTest, should_return_facing_N_given_R_and_facing_W)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'W'}));
    executor->Execute("R");
    const Pose target{0, 0, 'N'};
    ASSERT_EQ(target, executor->Query());
}

// 测试14：朝向N，执行R→E
TEST(ExecutorTest, should_return_facing_E_given_R_and_facing_N)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'N'}));
    executor->Execute("R");
    const Pose target{0, 0, 'E'};
    ASSERT_EQ(target, executor->Query());
}
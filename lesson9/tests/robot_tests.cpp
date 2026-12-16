#include "QuadrupedRobot.h"
#include "engineer.h"
#include <gtest/gtest.h>
#include <string>
#include <utility>

// Для каждого TEST_F заново создаются два робота
class RobotFixture : public ::testing::Test {
protected:
    QuadrupedRobot first{"Zhora", 90};
    QuadrupedRobot second;

    Engineer engineer;
};

TEST_F(RobotFixture, DefaultConstructor)
{
    EXPECT_EQ(second.getName(), "Robot");
    EXPECT_EQ(second.getBattery(), 100);
}

TEST_F(RobotFixture, InitializationConstructor)
{
    EXPECT_EQ(first.getName(), "Zhora");
    EXPECT_EQ(first.getBattery(), 90);
    EXPECT_NE(first.Getid(), second.Getid());
}

TEST_F(RobotFixture, SetName)
{
    first.setName("Gosha");
    EXPECT_EQ(first.getName(), "Gosha");

    first.setName("");
    EXPECT_EQ(first.getName(), "Robot");
}

TEST_F(RobotFixture, SetBattery)
{
    first.setBattery(75);
    EXPECT_EQ(first.getBattery(), 75);

    first.setBattery(150);
    EXPECT_EQ(first.getBattery(), 100);

    first.setBattery(-1);
    EXPECT_EQ(first.getBattery(), 0);
}

TEST_F(RobotFixture, NormalizeConstructorArguments)
{
    QuadrupedRobot robot("", -15);
    EXPECT_EQ(robot.getName(), "Robot");
    EXPECT_EQ(robot.getBattery(), 0);
}

TEST_F(RobotFixture, CopyConstructor)
{
    engineer.changeHistory(first, 3, 15.7);
    QuadrupedRobot copy(first);

    EXPECT_NE(copy.Getid(), first.Getid());
    engineer.changeHistory(first, 3, 8.0);
    EXPECT_DOUBLE_EQ(copy.getHistory(3), 15.7);

    first.setName("Bob");
    first.setBattery(20);
    EXPECT_EQ(copy.getName(), "Zhora");
    EXPECT_EQ(copy.getBattery(), 90);
}

TEST_F(RobotFixture, MoveConstructor)
{
    const std::string id = first.Getid();
    engineer.changeHistory(first, 3, 15.7);

    QuadrupedRobot moved(std::move(first));

    EXPECT_NE(moved.Getid(), id);
    EXPECT_EQ(first.Getid(), id);
    EXPECT_EQ(moved.getName(), "Zhora");
    EXPECT_EQ(moved.getBattery(), 90);
    EXPECT_DOUBLE_EQ(moved.getHistory(3), 15.7);
}

TEST_F(RobotFixture, CopyAssignment)
{
    const std::string id = second.Getid();
    engineer.changeHistory(first, 3, 15.7);
    QuadrupedRobot& result = (second = first);

    EXPECT_EQ(&result, &second);
    EXPECT_EQ(second.Getid(), id);
    engineer.changeHistory(first, 3, 8.0);
    EXPECT_DOUBLE_EQ(second.getHistory(3), 15.7);

    first.setName("Bob");
    first.setBattery(20);
    EXPECT_EQ(second.getName(), "Zhora");
    EXPECT_EQ(second.getBattery(), 90);
}

TEST_F(RobotFixture, MoveAssignment)
{
    const std::string id = second.Getid();
    engineer.changeHistory(first, 3, 15.7);

    QuadrupedRobot& result = (second = std::move(first));

    EXPECT_EQ(&result, &second);
    EXPECT_EQ(second.Getid(), id);
    EXPECT_EQ(second.getName(), "Zhora");
    EXPECT_EQ(second.getBattery(), 90);
    EXPECT_DOUBLE_EQ(second.getHistory(3), 15.7);
}

TEST_F(RobotFixture, CopySelfAssignment)
{
    engineer.changeHistory(first, 3, 15.7);
    first = first;

    EXPECT_EQ(first.getName(), "Zhora");
    EXPECT_EQ(first.getBattery(), 90);
    EXPECT_DOUBLE_EQ(first.getHistory(3), 15.7);
}

TEST_F(RobotFixture, MoveSelfAssignment)
{
    engineer.changeHistory(first, 3, 15.7);
    first = std::move(first);

    EXPECT_EQ(first.getName(), "Zhora");
    EXPECT_EQ(first.getBattery(), 90);
    EXPECT_DOUBLE_EQ(first.getHistory(3), 15.7);
}

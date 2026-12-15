#include "QuadrupedRobot.h"
#include <gtest/gtest.h>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>

// Для каждого TEST_F заново создаются два робота
class RobotFixture : public ::testing::Test {
protected:
    QuadrupedRobot first{"Zhora", 90};
    QuadrupedRobot second;

    // В printstate() последним выводится адрес массива истории
    std::string historyAddress(const QuadrupedRobot& robot) const
    {
        std::ostringstream output;
        auto* previous = std::cout.rdbuf(output.rdbuf());
        robot.printstate();
        std::cout.rdbuf(previous);

        std::istringstream state(output.str());
        std::string address;
        std::getline(state, address, '|');
        std::getline(state, address, '|');
        state >> address;
        EXPECT_FALSE(address.empty());
        return address;
    }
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
    QuadrupedRobot copy(first);

    EXPECT_NE(copy.Getid(), first.Getid());
    EXPECT_NE(historyAddress(copy), historyAddress(first));

    first.setName("Bob");
    first.setBattery(20);
    EXPECT_EQ(copy.getName(), "Zhora");
    EXPECT_EQ(copy.getBattery(), 90);
}

TEST_F(RobotFixture, MoveConstructor)
{
    const std::string id = first.Getid();
    const std::string history = historyAddress(first);

    QuadrupedRobot moved(std::move(first));

    EXPECT_NE(moved.Getid(), id);
    EXPECT_EQ(first.Getid(), id);
    EXPECT_EQ(moved.getName(), "Zhora");
    EXPECT_EQ(moved.getBattery(), 90);
    EXPECT_EQ(historyAddress(moved), history);
    EXPECT_NE(historyAddress(first), history);
}

TEST_F(RobotFixture, CopyAssignment)
{
    const std::string id = second.Getid();
    QuadrupedRobot& result = (second = first);

    EXPECT_EQ(&result, &second);
    EXPECT_EQ(second.Getid(), id);
    EXPECT_NE(historyAddress(second), historyAddress(first));

    first.setName("Bob");
    first.setBattery(20);
    EXPECT_EQ(second.getName(), "Zhora");
    EXPECT_EQ(second.getBattery(), 90);
}

TEST_F(RobotFixture, MoveAssignment)
{
    const std::string id = second.Getid();
    const std::string history = historyAddress(first);

    QuadrupedRobot& result = (second = std::move(first));

    EXPECT_EQ(&result, &second);
    EXPECT_EQ(second.Getid(), id);
    EXPECT_EQ(second.getName(), "Zhora");
    EXPECT_EQ(second.getBattery(), 90);
    EXPECT_EQ(historyAddress(second), history);
    EXPECT_NE(historyAddress(first), history);
}

TEST_F(RobotFixture, CopySelfAssignment)
{
    const std::string history = historyAddress(first);
    first = first;

    EXPECT_EQ(first.getName(), "Zhora");
    EXPECT_EQ(first.getBattery(), 90);
    EXPECT_EQ(historyAddress(first), history);
}

TEST_F(RobotFixture, MoveSelfAssignment)
{
    const std::string history = historyAddress(first);
    first = std::move(first);

    EXPECT_EQ(first.getName(), "Zhora");
    EXPECT_EQ(first.getBattery(), 90);
    EXPECT_EQ(historyAddress(first), history);
}

#include <gtest/gtest.h>
#include <typeinfo>
#include "QuadrupedRobot.h"

template <typename T>
unsigned QuadrupedRobot<T>::liveCount = 0;

template <typename T>
std::string QuadrupedRobot<T>::nameclass = "QuadrupedRobot";

TEST(QuadrupedRobotTest, SetNameTest)
{
    QuadrupedRobot<int> robot("Zhora", 100);
    robot.setName("Gosha");
    EXPECT_EQ(robot.getName(), "Gosha");
}

TEST(QuadrupedRobotTest, DefaultConstructor)
{
    QuadrupedRobot<int> robot;
    EXPECT_EQ(robot.getName(), "Robot");
    EXPECT_EQ(robot.getBattery(), 100);
}

TEST(QuadrupedRobotTest, BatteryTypeMatchesTemplate)
{
    QuadrupedRobot<int> first("Zhora", 90);
    QuadrupedRobot<double> second("Bob", 80);

    EXPECT_TRUE(typeid(first.getBattery()) == typeid(int));
    EXPECT_TRUE(typeid(second.getBattery()) == typeid(double));
    EXPECT_EQ(first.getBattery(), 90);
    EXPECT_DOUBLE_EQ(second.getBattery(), 80.0);
}

TEST(QuadrupedRobotTest, SetBatteryTest)
{
    QuadrupedRobot<int> robot("Zhora", 90);
    robot.setBattery(150);
    EXPECT_EQ(robot.getBattery(), 100);
}

TEST(QuadrupedRobotTest, NormalizeTest)
{
    QuadrupedRobot<int> robot("", -15);
    EXPECT_EQ(robot.getBattery(), 0);
    EXPECT_EQ(robot.getName(), "Robot");
}

TEST(QuadrupedRobotTest, copyConstruct)
{
    QuadrupedRobot<int> original("Zhora", 73);
    QuadrupedRobot<int> copy(original);
    original.setName("Gosha");
    EXPECT_EQ(copy.getBattery(), 73);
    EXPECT_EQ(copy.getName(), "Zhora");
    EXPECT_NE(copy.Getid(), original.Getid());
}

TEST(QuadrupedRobotTest, op_copy)
{
    QuadrupedRobot<int> source("Zhora", 73);
    QuadrupedRobot<int> target("Bob", 20);
    const std::string targetId = target.Getid();
    target = source;
    EXPECT_EQ(target.getBattery(), 73);
    EXPECT_EQ(target.getName(), "Zhora");
    EXPECT_EQ(target.Getid(), targetId);
}

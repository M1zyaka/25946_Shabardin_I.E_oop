#include <gtest/gtest.h>
#include <stdexcept>
#include "QuadrupedRobot.h"

unsigned QuadrupedRobot::liveCount = 0;

TEST(QuadrupedRobotTest, SetNameTest)
{
QuadrupedRobot robot ("Zhora",100);
robot.setName("Gosha");
EXPECT_EQ(robot.getName(),"Gosha");
}

TEST(QuadrupedRobotTest,DefaultConstructor)
{
    QuadrupedRobot robot;
    EXPECT_EQ(robot.getName(), "Robot");
    EXPECT_EQ(robot.getBattery(), 100);
}

TEST(QuadrupedRobotTest, SetBatteryTest)
{
    QuadrupedRobot robot("Zhora", 90);
    EXPECT_THROW(robot.setBattery(150), std::out_of_range);
    EXPECT_THROW(robot.setBattery(-1), std::out_of_range);

    ASSERT_NO_THROW(robot.setBattery(80));
    EXPECT_EQ(robot.getBattery(), 80);
}

TEST(QuadrupedRobotTest, NormalizeTest)
{
    QuadrupedRobot robot("", 0);
    EXPECT_EQ(robot.getBattery(), 0);
    EXPECT_EQ(robot.getName(), "Robot");
}

TEST(QuadrupedRobotTest, ConstructorRejectsInvalidBattery)
{
    EXPECT_THROW(QuadrupedRobot("Zhora", -15), std::out_of_range);
    EXPECT_THROW(QuadrupedRobot("Zhora", 101), std::out_of_range);
}

TEST(QuadrupedRobotTest, copyConstruct)
{
    QuadrupedRobot original("Zhora",73);
    QuadrupedRobot copy(original);
    original.setName("Gosha");
    EXPECT_EQ(copy.getBattery(),73);
    EXPECT_EQ(copy.getName(),"Zhora");
}

TEST(QuadrupedRobotTest, op_copy)
{
    QuadrupedRobot source("Zhora",73);
    QuadrupedRobot target("Bob",20);
    target = source;
    EXPECT_EQ(target.getBattery(),73);
    EXPECT_EQ(target.getName(),"Zhora");
}

#include <gtest/gtest.h>
#include "QuadrupedRobot.h"

unsigned QuadrupedRobot::liveCount = 0;
std::string QuadrupedRobot::nameclass = "QuadrupedRobot";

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
    QuadrupedRobot robot("Zhora",90);
    robot.setBattery(150);
    EXPECT_EQ(robot.getBattery(),100);
}

TEST(QuadrupedRobotTest, NormalizeTest)
{
    QuadrupedRobot robot("",-15);
    EXPECT_EQ(robot.getBattery(),0);
    EXPECT_EQ(robot.getName(),"Robot");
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

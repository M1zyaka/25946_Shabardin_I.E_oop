#include "CargoRobot.h"
#include "RobotManufacturer.h"
#include <gtest/gtest.h>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <typeinfo>

TEST(RobotManufacturerTest, CreatesQuadrupedRobot)
{
    QuadrupedRobotManufacturer manufacturer("Quadruped Works", 120000, "2026-11-27");
    const RobotManufacturer& factory = manufacturer;
    std::unique_ptr<Robot> robot = factory.createRobot("Zhora");

    ASSERT_NE(robot.get(), nullptr);
    ASSERT_EQ(typeid(*robot), typeid(QuadrupedRobot));
    const QuadrupedRobot& quadruped = static_cast<const QuadrupedRobot&>(*robot);
    EXPECT_EQ(quadruped.getName(), "Zhora");
    EXPECT_EQ(quadruped.getBattery(), 90);
}

TEST(RobotManufacturerTest, CreatesCargoRobot)
{
    CargoRobotManufacturer manufacturer("Cargo Works", 180000, "2026-11-28");
    const RobotManufacturer& factory = manufacturer;
    std::unique_ptr<Robot> robot = factory.createRobot("Kesha");

    ASSERT_NE(robot.get(), nullptr);
    ASSERT_EQ(typeid(*robot), typeid(CargoRobot));
    const CargoRobot& cargo = static_cast<const CargoRobot&>(*robot);
    EXPECT_EQ(cargo.getName(), "Kesha");
    EXPECT_DOUBLE_EQ(cargo.getCargoWeight(), 12.5);
}

TEST(RobotManufacturerTest, CreatesAutonomousCargoRobot)
{
    AutonomousCargoRobotManufacturer manufacturer("Autonomous Works", 250000, "2026-11-29");
    const RobotManufacturer& factory = manufacturer;
    std::unique_ptr<Robot> robot = factory.createRobot("Max");

    ASSERT_NE(robot.get(), nullptr);
    ASSERT_EQ(typeid(*robot), typeid(AutonomousCargoRobot));
    const AutonomousCargoRobot& autonomous = static_cast<const AutonomousCargoRobot&>(*robot);
    EXPECT_EQ(autonomous.getName(), "Max");
    EXPECT_DOUBLE_EQ(autonomous.getCargoWeight(), 8.5);
    EXPECT_DOUBLE_EQ(autonomous.getAutonomousRange(), 40.0);
}

TEST(RobotManufacturerTest, CreatesSeparateRobotsOnEachCall)
{
    QuadrupedRobotManufacturer manufacturer("Quadruped Works", 120000, "2026-11-27");
    std::unique_ptr<Robot> first = manufacturer.createRobot("Zhora");
    std::unique_ptr<Robot> second = manufacturer.createRobot("Bob");

    ASSERT_NE(first.get(), nullptr);
    ASSERT_NE(second.get(), nullptr);
    EXPECT_NE(first.get(), second.get());
}

TEST(RobotManufacturerTest, PrintsOfferAndDemonstratesMovement)
{
    AutonomousCargoRobotManufacturer manufacturer("Autonomous Works", 250000, "2026-11-29");
    const RobotManufacturer& factory = manufacturer;

    std::ostringstream output;
    std::streambuf* previous = std::cout.rdbuf(output.rdbuf());
    factory.printOffer("Max");
    std::cout.rdbuf(previous);

    const std::string text = output.str();
    EXPECT_NE(text.find("Manufacturer: Autonomous Works\n"), std::string::npos);
    EXPECT_NE(text.find("Price: 250000 RUB\n"), std::string::npos);
    EXPECT_NE(text.find("Production date: 2026-11-29\n"), std::string::npos);
    EXPECT_NE(text.find("Movement demo: Max moves autonomously with 8.5 kg of cargo. Range: 40 km\n"),
              std::string::npos);
}

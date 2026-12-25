#include <gtest/gtest.h>

#include <stdexcept>

#include "car.hpp"
#include "pid_controller.hpp"

TEST(PidController, ProportionalPartFollowsTheError)
{
    PidController controller({2.0, 0.0, 0.0}, -100.0, 100.0);
    EXPECT_DOUBLE_EQ(controller.update(10.0, 7.0, 0.1), 6.0);
}

TEST(PidController, IntegralPartGrowsWhileTheErrorStays)
{
    PidController controller({0.0, 1.0, 0.0}, -100.0, 100.0);
    EXPECT_DOUBLE_EQ(controller.update(1.0, 0.0, 0.5), 0.5);
    EXPECT_DOUBLE_EQ(controller.update(1.0, 0.0, 0.5), 1.0);
}

TEST(PidController, DerivativePartSlowsAFastChange)
{
    PidController controller({0.0, 0.0, 1.0}, -100.0, 100.0);
    EXPECT_DOUBLE_EQ(controller.update(10.0, 0.0, 1.0), 0.0);
    EXPECT_DOUBLE_EQ(controller.update(10.0, 4.0, 1.0), -4.0);
}

TEST(PidController, OutputStaysInsideTheLimits)
{
    PidController controller({100.0, 0.0, 0.0}, 0.0, 1.0);
    EXPECT_DOUBLE_EQ(controller.update(10.0, 0.0, 0.1), 1.0);
    EXPECT_DOUBLE_EQ(controller.update(0.0, 10.0, 0.1), 0.0);
}

TEST(PidController, DoesNotCollectErrorWhileAtTheLimit)
{
    PidController controller({0.0, 1.0, 0.0}, 0.0, 1.0);
    for (int step = 0; step < 100; ++step) {
        controller.update(10.0, 0.0, 1.0);  // far too much error, output stuck at 1
    }
    EXPECT_DOUBLE_EQ(controller.update(0.0, 0.0, 1.0), 0.0);  // recovers at once
}

TEST(PidController, RejectsAZeroTimeStep)
{
    PidController controller({1.0, 0.0, 0.0}, 0.0, 1.0);
    EXPECT_THROW(controller.update(1.0, 0.0, 0.0), std::invalid_argument);
}

TEST(CruiseControl, HoldsTheSpeedOnAHill)
{
    Car car;
    PidController controller({0.2, 0.03, 0.05}, 0.0, 1.0);
    for (int step = 0; step < 2400; ++step) {
        car.drive(controller.update(25.0, car.speed(), 0.05), 0.05, 0.05);
    }
    EXPECT_NEAR(car.speed(), 25.0, 0.1);
}

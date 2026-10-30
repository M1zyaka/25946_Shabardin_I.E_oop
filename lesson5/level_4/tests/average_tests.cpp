#include "average.h"
#include <gtest/gtest.h>

TEST(Average, Integers) {
    EXPECT_EQ(first::average(2, 6), 4);
    EXPECT_EQ(first::average(0, 0), 0);
    EXPECT_EQ(first::average(-6, -2), -4);
    EXPECT_EQ(first::average(-4, 4), 0);
}

TEST(Average, TruncatesTowardZero) {
    EXPECT_EQ(first::average(2, 5), 3);
    EXPECT_EQ(first::average(-2, -5), -3);
}

TEST(Average, RandomIntegers) {
    for (int i = 0; i < 100; ++i) {
        const int result = second::average(-2, -5);
        EXPECT_GE(result, -3);
        EXPECT_LE(result, 997);
    }
}

TEST(Average, RandomZero) {
    for (int i = 0; i < 100; ++i) {
        const int result = second::average(0, 0);
        EXPECT_GE(result, 0);
        EXPECT_LE(result, 1000);
    }
}

// Демонстрации запускаются отдельно с --gtest_also_run_disabled_tests.
TEST(FailureDemo, DISABLED_ExpectContinues) {
    EXPECT_EQ(first::average(2, 6), 0);
    EXPECT_EQ(first::average(2, 6), 1); // Выполнится: две ошибки в одном тесте.
}

TEST(FailureDemo, DISABLED_AssertStops) {
    ASSERT_EQ(first::average(2, 6), 0);
    EXPECT_EQ(first::average(2, 6), 1); // Не выполнится: ASSERT завершает тест.
}

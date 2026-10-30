#include "average.h"
#include <gtest/gtest.h>

// 5.III, 5.V. Целые числа и отбрасывание дробной части.
TEST(Average, Integers) {
    EXPECT_EQ((first::average<int, int>(2, 6)), 4);
    EXPECT_EQ((first::average<int, int>(0, 0)), 0);
    EXPECT_EQ((first::average<int, int>(2, 5)), 3);
    EXPECT_EQ((first::average<int, int>(-2, -5)), -3);
}

// 5.V. Разные типы аргументов и результата.
TEST(Average, TypeConversion) {
    EXPECT_DOUBLE_EQ((first::average<int, double>(2, 5)), 3.5);
    EXPECT_EQ((first::average<double, int>(2.5, 6.5)), 4);
    EXPECT_DOUBLE_EQ((first::average<double, double>(2.5, 6.5)), 4.5);
}

// 5.III, 5.V. Случайный результат проверяется по допустимому диапазону.
TEST(Average, RandomIntegers) {
    for (int i = 0; i < 100; ++i) {
        int result = second::average<int, int>(-2, -5);
        EXPECT_GE(result, -3);
        EXPECT_LE(result, 997);
    }
}

// 5.V. При T2=double дробная часть сохраняется и для целых аргументов.
TEST(Average, RandomTypeConversion) {
    for (int i = 0; i < 100; ++i) {
        double result = second::average<int, double>(2, 5);
        EXPECT_GE(result, 3.5);
        EXPECT_LE(result, 1003.5);
        double addition = result - 3.5;
        EXPECT_DOUBLE_EQ(addition, static_cast<int>(addition));

        double negative = second::average<int, double>(-2, -5);
        EXPECT_GE(negative, -3.5);
        EXPECT_LE(negative, 996.5);
        double negative_addition = negative + 3.5;
        EXPECT_DOUBLE_EQ(negative_addition, static_cast<int>(negative_addition));

        // При T2=int среднее 4.5 усекается до 4 перед случайной прибавкой.
        int integer = second::average<double, int>(2.5, 6.5);
        EXPECT_GE(integer, 4);
        EXPECT_LE(integer, 1004);
    }
}

// 5.V. При T2=double случайная целая прибавка сохраняет дробную часть.
TEST(Average, RandomDoubles) {
    for (int i = 0; i < 100; ++i) {
        double result = second::average<double, double>(2.5, 6.5);
        EXPECT_GE(result, 4.5);
        EXPECT_LE(result, 1004.5);
        EXPECT_DOUBLE_EQ(result - 4.5, static_cast<int>(result - 4.5));
    }
}

// 5.III. EXPECT продолжает тест: будут две ошибки.
TEST(FailureDemo, DISABLED_ExpectContinues) {
    EXPECT_EQ((first::average<int, int>(2, 6)), 0);
    EXPECT_EQ((first::average<int, int>(2, 6)), 1);
}

// 5.III. ASSERT завершает тест: будет одна ошибка.
TEST(FailureDemo, DISABLED_AssertStops) {
    ASSERT_EQ((first::average<int, int>(2, 6)), 0);
    EXPECT_EQ((first::average<int, int>(2, 6)), 1);
}

#include "average.h"
#include <gtest/gtest.h>

// 5.III, 5.V. Обычное среднее и преобразования типов.
TEST(Average, Normal) {
    EXPECT_EQ((first::average<int, int>(2, 6)), 4);
    EXPECT_EQ((first::average<int, int>(-2, -5)), -3);
    EXPECT_DOUBLE_EQ((first::average<int, double>(2, 5)), 3.5);
    EXPECT_EQ((first::average<double, int>(2.5, 6.5)), 4);
}

// 5.III, 5.V. Проверка диапазона случайного результата.
TEST(Average, Random) {
    for (int i = 0; i < 100; ++i) {
        int result = second::average<int, int>(2, 6);
        EXPECT_GE(result, 4);
        EXPECT_LE(result, 1004);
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

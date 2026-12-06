#include <unity.h>
#include "navigation.h"
#include <cmath>

void setUp() {
}

void tearDown() {
}

void test_degreesToRadians() {

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000001, 0.0,
        degreesToRadians(0.0)
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000001, 1.570796326794897,
        degreesToRadians(90.0)
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000001,
        3.141592653589793,
        degreesToRadians(180.0)
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000001,
        -1.570796327,
        degreesToRadians(-90.0)
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000001,
        6.283185307,
        degreesToRadians(360)
    );
}

void test_radiansToDegrees() {

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000001, 0.0,
        radiansToDegrees(0.0)
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000001, 90.0,
        radiansToDegrees(1.570796327)
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000001, 180.0,
        radiansToDegrees(3.141592654)
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000001, -180.0,
        radiansToDegrees(-3.141592654)
    );

}

void test_calculateDistance() {

    TEST_ASSERT_DOUBLE_WITHIN(
        0.02, 0.00,
        calculateDistance({0.0, 0.0}, {0.0, 0.0})
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.02, 111194.93,
        calculateDistance({0.0, 0.0}, {0.0, 1.0})
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.02, 111194.93,
        calculateDistance({0.0, 0.0}, {1.0, 0.0})
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.02, 55596.93,
        calculateDistance({60.0, 0.0}, {60.0, 1.0})
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.02, 222389.85,
        calculateDistance({0.0, 179.0}, {0.0, -179.0})
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.02, 20015086.80,
        calculateDistance({0.0, 0.0}, {0.0, 180.0})
    );

}

void test_calculateBearing(){

    TEST_ASSERT_DOUBLE_WITHIN(
        0.001, 0.0,
        calculateBearing({0.0, 0.0}, {1.0, 0.0})
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.001, 90.0,
        calculateBearing({0.0, 0.0}, {0.0, 1.0})
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.001, 180.0,
        calculateBearing({0.0, 0.0}, {-1.0, 0.0})
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.001, 270.0,
        calculateBearing({0.0, 0.0}, {0.0, -1.0})
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.001, 44.995636,
        calculateBearing({0.0, 0.0}, {1.0, 1.0})
    );

    TEST_ASSERT_TRUE(std::isnan(calculateBearing({0.0, 0.0}, {0.0, 0.0})));

    TEST_ASSERT_TRUE(std::isnan(calculateBearing({0.0, 0.0}, {0.0, 180.0})));
    
}

void test_normalizeAngle(){
    TEST_ASSERT_DOUBLE_WITHIN(
        0.000001, 45.0,
        normalizeAngle(45.0)
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000001, 315.0,
        normalizeAngle(-45.0)
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000001, 0.0,
        normalizeAngle(360.0)
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000001, 90.0,
        normalizeAngle(450.0)
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000001, 270.0,
        normalizeAngle(-810.0)
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000001, 0.0,
        normalizeAngle(720.0)
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000001, 329.5,
        normalizeAngle(-30.5)
    );

}

void test_calculateHeadingError(){
    TEST_ASSERT_DOUBLE_WITHIN(
        0.000001, 50.0,
        calculateHeadingError(30.0, 80.0)
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000001, -50.0,
        calculateHeadingError(80.0, 30.0)
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000001, 20.0,
        calculateHeadingError(350.0, 10.0)
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000001, -20.0,
        calculateHeadingError(10.0, 350.0)
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000001, 0.0,
        calculateHeadingError(90.0, 90.0)
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000001, -180.0,
        calculateHeadingError(0.0, 180.0)
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000001, 90.0,
        calculateHeadingError(270.0, 0.0)
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000001, 120.0,
        calculateHeadingError(280.0, 40.0)
    );
}

int main() {
    UNITY_BEGIN();

    RUN_TEST(test_degreesToRadians);
    RUN_TEST(test_radiansToDegrees);
    RUN_TEST(test_calculateDistance);
    RUN_TEST(test_calculateBearing);
    RUN_TEST(test_normalizeAngle);
    RUN_TEST(test_calculateHeadingError);

    return UNITY_END();
}
#include <unity.h>
#include <cmath>
#include "navigation_state.h"

void setUp() {
}

void tearDown() {
}

void test_eastwardNavigation(){
    NavigationInput input = {
        {0.0, 0.0},
        {0.0, 1.0},
        30.0
    };

    NavigationOutput output = processNavigation(input);

    TEST_ASSERT_DOUBLE_WITHIN(0.02, 111194.93, output.distance);
    TEST_ASSERT_DOUBLE_WITHIN(0.001, 90.0, output.bearing);
    TEST_ASSERT_DOUBLE_WITHIN(0.001, 60.0, output.headingError);
    TEST_ASSERT_FALSE(output.arrived);
} 

void test_westwardNavigation(){
    NavigationInput input = {
        {0.0, 0.0},
        {0.0, -1.0},
        30.0
    };

    NavigationOutput output = processNavigation(input);

    TEST_ASSERT_DOUBLE_WITHIN(0.02, 111194.93, output.distance);
    TEST_ASSERT_DOUBLE_WITHIN(0.001, 270.0, output.bearing);
    TEST_ASSERT_DOUBLE_WITHIN(0.001, -120.0, output.headingError);
    TEST_ASSERT_FALSE(output.arrived);
}

void test_exactArrival(){
    NavigationInput input = {
        {0.0, 0.0},
        {0.0, 0.0},
        90.0
    };

    NavigationOutput output = processNavigation(input);

    TEST_ASSERT_DOUBLE_WITHIN(0.02, 0.0, output.distance);
    TEST_ASSERT_TRUE(std::isnan(output.bearing));
    TEST_ASSERT_TRUE(std::isnan(output.headingError));
    TEST_ASSERT_TRUE(output.arrived);
}

void test_withinThreshold(){
    NavigationInput input = {
        {0.0, 0.0},
        {0.0, 0.00003},
        90.0
    };

    NavigationOutput output = processNavigation(input);

    TEST_ASSERT_DOUBLE_WITHIN(0.02, 3.34, output.distance);
    TEST_ASSERT_TRUE(std::isnan(output.bearing));
    TEST_ASSERT_TRUE(std::isnan(output.headingError));
    TEST_ASSERT_TRUE(output.arrived);
}

void test_outsideThreshold(){
    NavigationInput input = {
        {0.0, 0.0},
        {0.0, 0.00006},
        90.0
    };

    NavigationOutput output = processNavigation(input);

    TEST_ASSERT_DOUBLE_WITHIN(0.02, 6.67, output.distance);
    TEST_ASSERT_DOUBLE_WITHIN(0.001, 90.0, output.bearing);
    TEST_ASSERT_DOUBLE_WITHIN(0.001, 0.0, output.headingError);
    TEST_ASSERT_FALSE(output.arrived);
}

void test_antipodal(){
    NavigationInput input = {
        {0.0, 0.0},
        {0.0, 180.0},
        0.0
    };

    NavigationOutput output = processNavigation(input);

    TEST_ASSERT_DOUBLE_WITHIN(0.02, 20015086.80, output.distance);
    TEST_ASSERT_TRUE(std::isnan(output.bearing));
    TEST_ASSERT_TRUE(std::isnan(output.headingError));
    TEST_ASSERT_FALSE(output.arrived);
}

int main(){
    UNITY_BEGIN();

    RUN_TEST(test_eastwardNavigation);
    RUN_TEST(test_westwardNavigation);
    RUN_TEST(test_exactArrival);
    RUN_TEST(test_withinThreshold);
    RUN_TEST(test_outsideThreshold);
    RUN_TEST(test_antipodal);

    return UNITY_END();
}
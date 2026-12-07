#include <unity.h>
#include "simulation.h"

void setUp(){
    resetSimulation();
}
void tearDown(){

}
void test_initialFrame(){
    SensorFrame frame = getSimulationFrame();

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000000001, 0.0, frame.position.latitude
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000000001, 0.00000, frame.position.longitude
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000001, 0.0, frame.heading
    );

}
void test_advanceFrame(){
    advanceSimulation();
    SensorFrame frame = getSimulationFrame();

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000000001, 0.0, frame.position.latitude
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000000001, 0.00020, frame.position.longitude
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000001, 45.0, frame.heading
    );

}
void test_multipleAdvances(){
    advanceSimulation();
    advanceSimulation();
    advanceSimulation();
    SensorFrame frame = getSimulationFrame();

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000000001, 0.0, frame.position.latitude
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000000001, 0.00060, frame.position.longitude
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000001, 120.0, frame.heading
    );

}
void test_finalFrameBounds(){
    for (int i = 0; i < 100; i++){
        advanceSimulation();
    }
    SensorFrame frame = getSimulationFrame();

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000000001, 0.0, frame.position.latitude
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000000001, 0.00100, frame.position.longitude
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000001, 90.0, frame.heading
    );

}
void test_resetSimulation(){
    advanceSimulation();
    advanceSimulation();
    advanceSimulation();
    
    resetSimulation();

    SensorFrame frame = getSimulationFrame();

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000000001, 0.0, frame.position.latitude
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000000001, 0.00000, frame.position.longitude
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000001, 0.0, frame.heading
    );

}
void test_frameIndependence(){
    SensorFrame frame = getSimulationFrame();

    frame.heading = 270.0;
    frame.position.longitude = 99.0;

    SensorFrame frame2 = getSimulationFrame();
    
    TEST_ASSERT_DOUBLE_WITHIN(
        0.000000001, 0.0, frame2.position.latitude
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000000001, 0.00000, frame2.position.longitude
    );

    TEST_ASSERT_DOUBLE_WITHIN(
        0.000001, 0.0, frame2.heading
    );

}

int main(){
    UNITY_BEGIN();

    RUN_TEST(test_initialFrame);
    RUN_TEST(test_advanceFrame);
    RUN_TEST(test_multipleAdvances);
    RUN_TEST(test_finalFrameBounds);
    RUN_TEST(test_resetSimulation);
    RUN_TEST(test_frameIndependence);

    return UNITY_END();
}
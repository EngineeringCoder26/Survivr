#pragma once

#include "navigation.h"

struct SensorFrame{
    Coordinate position;
    double heading;
};

void resetSimulation();
void advanceSimulation();
SensorFrame getSimulationFrame();
#include "simulation.h"
#include <cstddef>

static constexpr SensorFrame frames[] = {
    {{0.0, 0.00000}, 0.0},
    {{0.0, 0.00020}, 45.0},
    {{0.0, 0.00040}, 90.0},
    {{0.0, 0.00060}, 120.0},
    {{0.0, 0.00080}, 90.0},
    {{0.0, 0.00098}, 90.0},
    {{0.0, 0.00100}, 90.0},
};

constexpr std::size_t FRAME_COUNT = sizeof(frames) / sizeof(frames[0]);

static std::size_t currentFrame = 0;

void resetSimulation(){
    currentFrame = 0;
}

void advanceSimulation(){
    if (currentFrame < FRAME_COUNT - 1){
        currentFrame++;
    }
}

SensorFrame getSimulationFrame(){
    return frames[currentFrame];
}
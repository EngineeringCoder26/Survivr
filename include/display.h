#pragma once

#include "navigation_state.h"

void initOLED();
void renderDisplay(
    unsigned long currentSeconds,
    const NavigationSnapshot& snapshot
);
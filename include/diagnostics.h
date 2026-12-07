#pragma once

#include "navigation_state.h"

void displayStartup();
void printUptime(unsigned long currentSeconds); 
void printNavigation(
    const NavigationInput& input,
    const NavigationOutput& output
);
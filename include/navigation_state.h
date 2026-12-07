#pragma once

#include "navigation.h"

struct NavigationInput{
    Coordinate currentPosition;
    Coordinate destination;
    double heading;
};

struct NavigationOutput{
    double distance;
    double bearing;
    double headingError;
    bool arrived;
};

NavigationOutput processNavigation(const NavigationInput& input);

struct NavigationSnapshot{
    NavigationInput input;
    NavigationOutput output;
    bool valid;
};

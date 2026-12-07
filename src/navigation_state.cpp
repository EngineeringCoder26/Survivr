#include "navigation_state.h"
#include <limits>

constexpr double ARRIVAL_THRESHOLD_M = 5.0;

NavigationOutput processNavigation(const NavigationInput& input){
    NavigationOutput output{};

    output.distance = calculateDistance(input.currentPosition, input.destination);
    if (output.distance <= ARRIVAL_THRESHOLD_M){ //if arrived 
        output.arrived = true;
        output.bearing = std::numeric_limits<double>::quiet_NaN();
        output.headingError = std::numeric_limits<double>::quiet_NaN();
        return output;
    }
    else{ //if not arrived 
        output.arrived = false;
        output.bearing = calculateBearing(input.currentPosition, input.destination);
        output.headingError = calculateHeadingError(input.heading, output.bearing);
        return output;
    }
}
#include "navigation.h"
#include <cmath>
#include <limits>

constexpr double NAV_PI = 3.14159265358979323846;
constexpr double EARTH_RADIUS_M = 6371000.0;
constexpr double BEARING_EPSILON = 1e-12;

double degreesToRadians(double degrees){
    return degrees * NAV_PI / 180.0;
}
double radiansToDegrees(double radians){
    return radians * 180.0 / NAV_PI;
}
double calculateDistance(Coordinate start, Coordinate destination){
    double latA = degreesToRadians(start.latitude);
    double lonA = degreesToRadians(start.longitude);

    double latB = degreesToRadians(destination.latitude);
    double lonB = degreesToRadians(destination.longitude);

    double deltaLat = latB - latA;
    double deltaLon = lonB - lonA;

    double sinHalfLat = std::sin(deltaLat / 2.0);
    double sinHalfLatSquared = sinHalfLat * sinHalfLat;
    
    double sinHalfLon = std::sin(deltaLon / 2.0);
    double sinHalfLonSquared = sinHalfLon * sinHalfLon;

    double a = sinHalfLatSquared + std::cos(latA) * std::cos(latB) * sinHalfLonSquared;

    if (a > 1.0){
        a = 1.0;
    }
    else if (a < 0.0){
        a = 0.0;
    }
    double c = 2.0 * std::atan2(std::sqrt(a), std::sqrt(1.0 - a));

    return EARTH_RADIUS_M * c;
}
double calculateBearing(Coordinate start, Coordinate destination){
    double latA = degreesToRadians(start.latitude);
    double lonA = degreesToRadians(start.longitude);

    double latB = degreesToRadians(destination.latitude);
    double lonB = degreesToRadians(destination.longitude);

    double deltaLon = lonB - lonA;

    double y = std::sin(deltaLon) * std::cos(latB);
    double x = std::cos(latA) * std::sin(latB) 
             - std::sin(latA) * std::cos(latB) * std::cos(deltaLon);

    if ((std::abs(x) < BEARING_EPSILON) && (std::abs(y) < BEARING_EPSILON)){
        return std::numeric_limits<double>::quiet_NaN();
    }
    
    double theta = std::atan2(y,x);

    return normalizeAngle(radiansToDegrees(theta));
}
double normalizeAngle(double angle){
    double result = std::fmod(angle, 360.0);
    if (result < 0){
        result += 360.0;
    }
    return result;
}
double calculateHeadingError(double heading, double bearing){
    return normalizeAngle(bearing - heading + 180.0) - 180.0;
}
#pragma once 

struct Coordinate 
{
    double latitude;
    double longitude;
};

double degreesToRadians(double degrees);
double radiansToDegrees(double radians);
double calculateDistance(Coordinate start, Coordinate destination);
double calculateBearing(Coordinate start, Coordinate destination);
double normalizeAngle(double angle);
double calculateHeadingError(double heading, double bearing);
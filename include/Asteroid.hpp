#ifndef ASTEROID_HPP
#define ASTEROID_HPP

#include "Shape.hpp"

class Asteroid : public Shape {
public:
    Asteroid(double x, double y, double z, double radius);
    bool checkIntersection(double x, double y, double z) const override;

private:
    double x, y, z, radius;
};

#endif

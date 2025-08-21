#include "Asteroid.hpp"
#include "Error.hpp"
#include <cmath>

Asteroid::Asteroid(double x, double y, double z, double radius) : x(x), y(y), z(z), radius(radius) {
    if (radius <= 0)
        THROW_ERROR("Asteroid radius must be positive");
}

bool Asteroid::checkIntersection(double px, double py, double pz) const {
    double dx = px - x;
    double dy = py - y;
    double dz = pz - z;
    double distance = std::sqrt(dx * dx + dy * dy + dz * dz);
    return distance <= radius;
}

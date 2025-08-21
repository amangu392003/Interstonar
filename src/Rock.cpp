#include "Rock.hpp"
#include "Planet.hpp"
#include "Error.hpp"

Rock::Rock(double x, double y, double z, double vx, double vy, double vz)
    : x(x), y(y), z(z), vx(vx), vy(vy), vz(vz) {}

void Rock::move(double deltaTime) {
    if (deltaTime <= 0)
        THROW_ERROR("Delta time must be positive");
    x += vx * deltaTime;
    y += vy * deltaTime;
    z += vz * deltaTime;
}

void Rock::displayPosition() const {
    std::cout << "Rock position: (" << x << ", " << y << ", " << z << ")\n";
}

bool Rock::checkCollisionWithPlanet(const Planet& planet) {
    double dx = x - planet.getX();
    double dy = y - planet.getY();
    double dz = z - planet.getZ();
    double distance = std::sqrt(dx * dx + dy * dy + dz * dz);
    return distance < planet.getRadius();
}

double Rock::getX() const { return x; }
double Rock::getY() const { return y; }
double Rock::getZ() const { return z; }

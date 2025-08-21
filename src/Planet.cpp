#include "Planet.hpp"
#include "Error.hpp"

Planet::Planet(std::string name, double mass, double radius, double x, double y, double z, double vx, double vy, double vz)
    : name(name), mass(mass), radius(radius), x(x), y(y), z(z), vx(vx), vy(vy), vz(vz) {
    if (mass <= 0)
        THROW_ERROR("Planet mass must be positive");
    if (radius <= 0)
        THROW_ERROR("Planet radius must be positive");
}

void Planet::updatePosition(double deltaTime) {
    x += vx * deltaTime;
    y += vy * deltaTime;
    z += vz * deltaTime;
}

void Planet::mergeWith(Planet& other) {
    this->mass += other.getMass();
    this->radius = std::cbrt(std::pow(this->radius, 3) + std::pow(other.getRadius(), 3));
    this->x = (this->x + other.getX()) / 2;
    this->y = (this->y + other.getY()) / 2;
    this->z = (this->z + other.getZ()) / 2;
    this->vx = (this->vx + other.vx) / 2;
    this->vy = (this->vy + other.vy) / 2;
    this->vz = (this->vz + other.vz) / 2;
}

double Planet::getMass() const {
    return mass;
}

double Planet::getRadius() const {
    return radius;
}

double Planet::getX() const {
    return x;
}

double Planet::getY() const {
    return y;
}

double Planet::getZ() const {
    return z;
}

std::string Planet::getName() const {
    return name;
}

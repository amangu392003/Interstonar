#ifndef PLANET_HPP
#define PLANET_HPP

#include <string>
#include <cmath>

const double G = 6.67430e-11;

class Planet {
public:
    Planet(std::string name, double mass, double radius, double x, double y, double z, double vx, double vy, double vz);
    void updatePosition(double deltaTime);
    void mergeWith(Planet& other);
    double getMass() const;
    double getRadius() const;
    double getX() const;
    double getY() const;
    double getZ() const;
    std::string getName() const;

private:
    std::string name;
    double mass, radius, x, y, z, vx, vy, vz;
};

#endif

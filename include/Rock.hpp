#ifndef ROCK_HPP
#define ROCK_HPP

#include "Planet.hpp"

class Rock {
public:
    Rock(double x, double y, double z, double vx, double vy, double vz);
    void move(double deltaTime);
    void displayPosition() const;
    bool checkCollisionWithPlanet(const Planet& planet);
    double getX() const;
    double getY() const;
    double getZ() const;
public:
    double x, y, z;
    double vx, vy, vz;
};

#endif

#ifndef SHAPE_HPP
#define SHAPE_HPP

class Shape {
public:
    virtual bool checkIntersection(double x, double y, double z) const = 0;
};

#endif

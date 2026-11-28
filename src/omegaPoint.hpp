#ifndef OMEGAPOINT_HPP
#define OMEGAPOINT_HPP
#include <iostream>

struct OmegaPoint {
    double i {};
    double j {};
    double k {};

    OmegaPoint() = default;

    constexpr OmegaPoint(double i, double j, double k) 
        : i { i }, j { j }, k { k } {}
    
    constexpr OmegaPoint(const OmegaPoint& point) 
        : i { point.i }, j { point.j }, k { point.k } {}

    OmegaPoint& operator=(const OmegaPoint& point);
};

std::ostream& operator<<(std::ostream& out, const OmegaPoint& point);

bool operator==(const OmegaPoint& x, const OmegaPoint& y);

bool operator!=(const OmegaPoint& x, const OmegaPoint& y);

struct CartesianPoint {
    double x {};
    double y {};

    CartesianPoint (double x, double y) 
        : x { x }, y { y } {}
};

std::ostream& operator<<(std::ostream& out, const CartesianPoint& point);

#endif

#ifndef OMEGA_HPP
#define OMEGA_HPP

#include "omegaPoint.hpp"
#include "constants.hpp"


namespace Omega {
    double componentSum(const OmegaPoint& m);

    rgn getRegion(const OmegaPoint& s);

    CartesianPoint omegaToCartesian(const OmegaPoint& m);

    OmegaPoint vectorAddition(const OmegaPoint& x, const OmegaPoint& y);

    OmegaPoint vectorSubtraction(const OmegaPoint& x, const OmegaPoint& y);
    
    const std::array<OmegaPoint, 2> decomposeIntVector(const OmegaPoint& midpoint);

    double dotProduct(const OmegaPoint& x, const OmegaPoint& y);

    double magnitude(const OmegaPoint& point);
    

};

OmegaPoint operator+(const OmegaPoint& x, const OmegaPoint& y);

OmegaPoint operator-(const OmegaPoint& x, const OmegaPoint& y);

#endif

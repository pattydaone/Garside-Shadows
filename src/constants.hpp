#ifndef CONSTANTS_H
#define CONSTANTS_H

#include "omegaPoint.hpp"

constexpr OmegaPoint nullPoint { 0, 0, 0 };
constexpr OmegaPoint translation { 0, -1, 0 };

enum class area {
    err = 0,
    A,
    B,
    C
};

enum class rgn {
    null = 0,
    pmp,
    pmm,
    ppm,
    mpm,
    mpp,
    mmp,
    ppp
};

enum class dir {
    N,
    L,
    R,
    LD,
    RD,
    LU,
    RU
};

#endif

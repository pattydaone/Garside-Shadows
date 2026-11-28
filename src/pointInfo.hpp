#ifndef POINTINFO_HPP
#define POINTINFO_HPP

#include <array>
#include "constants.hpp"
#include "omegaPoint.hpp"
#include "omega.hpp"

struct DecompInfo {
    OmegaPoint point;
    std::array<dir, 2> dirs;

    DecompInfo(const OmegaPoint& suppliedPoint, void(*getDirection)(const OmegaPoint& x, std::array<dir, 2>& dirArr))
    : point { suppliedPoint } {
        getDirection(suppliedPoint + translation, dirs);
    }

    DecompInfo() = default;

    DecompInfo(const DecompInfo& copy)
    : point { copy.point }, dirs { copy.dirs } {}

    DecompInfo& operator=(const DecompInfo& supplied) {
        point = supplied.point;
        dirs = supplied.dirs;
        
        return *this;
    }
};

struct PointInfo {
    OmegaPoint point;
    rgn region;
    std::array<DecompInfo, 2> decomp {};
    std::array<rgn, 3> accessibleRegions;

    PointInfo(double i, double j, double k, void(*getAccessRegions)(std::array<rgn, 3>& arr, const std::array<OmegaPoint, 2>& decomp, const OmegaPoint& point),
              void(*getDirection)(const OmegaPoint& x, std::array<dir, 2>& dirArr)) 
    : point ( {i, j, k } ) {
        std::array<OmegaPoint, 2> temp { Omega::decomposeIntVector(point) };
        region = Omega::getRegion(point);
        getAccessRegions(accessibleRegions, temp, point);
        decomp[0] = DecompInfo { temp[0], getDirection };
        decomp[1] = DecompInfo { temp[1], getDirection };
    }

    PointInfo(const OmegaPoint& suppliedPoint, void(*getAccessRegions)(std::array<rgn, 3>& arr, const std::array<OmegaPoint, 2>& decomp, const OmegaPoint& point),
              void(*getDirection)(const OmegaPoint& x, std::array<dir, 2>& dirArr)) 
    : point ( suppliedPoint ) {
        std::array<OmegaPoint, 2> temp { Omega::decomposeIntVector(point) };
        region = Omega::getRegion(point);
        getAccessRegions(accessibleRegions, temp, point);
        decomp[0] = DecompInfo { temp[0], getDirection };
        decomp[1] = DecompInfo { temp[1], getDirection };
    }
};

inline bool operator==(const PointInfo& info, const OmegaPoint& point) {
    return info.point == point;
}

#endif

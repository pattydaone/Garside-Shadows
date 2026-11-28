#include "omegaPoint.hpp"

OmegaPoint& OmegaPoint::operator=(const OmegaPoint& point) {
    i = point.i;
    j = point.j;
    k = point.k;

    return *this;
}

std::ostream& operator<<(std::ostream& out, const OmegaPoint& point) {
    out << "(" << std::to_string(static_cast<int64_t>(point.i)) << ", " 
               << std::to_string(static_cast<int64_t>(point.j)) << ", "
               << std::to_string(static_cast<int64_t>(point.k)) << ")";
    return out;
}


bool operator==(const OmegaPoint& x, const OmegaPoint& y) {
    return x.i != y.i ? false : x.j != y.j ? false : x.k != y.k ? false : true; // most readable code oat
}

bool operator!=(const OmegaPoint& x, const OmegaPoint& y) {
    return !(x == y);
}

std::ostream& operator<<(std::ostream& out, const CartesianPoint& point) {
    out << "(" << std::to_string(point.x) << ", " << std::to_string(point.y) << ")";
    return out;
}

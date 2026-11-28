#include "omega.hpp"

#include <cassert>
#include <array>
#include <cmath>
#include <string>
#include <algorithm>

/*
 * Definitions and addition/subtraction algorithms are pulled from the following article: 
 * https://pmc.ncbi.nlm.nih.gov/articles/PMC8004019/#sec3-entropy-23-00373
 *
 * Decomposition algorithm can be found on my github TODO: Add link to this
 */

int64_t sign(double x) {
    if (x < 0) return -1;
    if (x > 0) return 1;

    return 0;
}

int64_t regionSign(double x, double sum) {
    if (x != 0) return sign(x);
    return sum <= 0 ? 1 : -1;
}

int64_t integerPart(double x) {
    return static_cast<int64_t>(x);
}

double fractionalPart(double x) {
    return x - integerPart(x);
}

double signedFractionalPart(double x) {
    return fractionalPart(x) < 0 ? fractionalPart(x) : fractionalPart(x) - 1;
}

int64_t absRoundingUp(double x) {
    return integerPart(x) + sign(fractionalPart(x));
}

OmegaPoint directSum(const OmegaPoint& x, const OmegaPoint& y) {
    return OmegaPoint { x.i + y.i, x.j + y.j, x.k + y.k };
}

int64_t Rsum(const OmegaPoint& s) {
    return absRoundingUp(s.i) + absRoundingUp(s.j) + absRoundingUp(s.k);
}

area getType(const OmegaPoint& x) {
    // Should be sufficient to determine whether i, j, or k is an integer as I don't need that much 
    // precision (most of the time these "double"s will just be ints)
    if (std::abs(x.i - static_cast<int64_t>(x.i)) < 0.000001) return area::A;
    else if (std::abs(x.j - static_cast<int64_t>(x.j)) < 0.00001) return area::B;
    else if (std::abs(x.k - static_cast<int64_t>(x.k)) < 0.00001) return area::C;
    return area::err;
}

area sameTypeA(const rgn& region, const int64_t rsum, const double signedJ, const double signedK) {
    switch (region) {
        case (rgn::pmm): {
            if (rsum == -1) return area::A;
            if (rsum == 0) return signedJ <= signedK ? area::B : area::C;
            if (rsum == -2) return signedJ >= signedK ? area::B : area::C;
        }
        
        case (rgn::mpp): {
            if (rsum == 1) return area::A;
            if (rsum == 0) return signedJ >= signedK ? area::B : area::C;
            if (rsum == 2) return signedJ <= signedK ? area::B : area::C;
        }
        
        default: {
            if (rsum == 0) return area::A;
            if (rsum == 1) return signedJ <= signedK ? area::B : area::C;
            if (rsum == -1) return signedJ >= signedK ? area::B : area::C;
        }
    }
    
    // I return A here because the given procedure does not succeed for only integer component vectors (lol),
    // or I've completely messed up the implementation (hopefully it's not this one).
    // As I have implemented in code, if a vector borders region A at all, it is classified as A. 
    // Therefore, dual-A vectors which only border A will be caught by this
    return area::A;
}

area sameTypeB(const rgn& region, const int64_t rsum, const double signedI, const double signedK) {
    switch (region) {
        case (rgn::mpm): {
            if (rsum == -1) return area::B;
            if (rsum == 0) return signedI <= signedK ? area::A : area::C;
            if (rsum == 2) return signedI >= signedK ? area::A : area::C;
        }

        case (rgn::pmp): {
            if (rsum == 1) return area::B;
            if (rsum == 0) return signedI >= signedK ? area::A : area::C;
            if (rsum == 2) return signedI <= signedK ? area::A : area::C;
        }

        default: {
            if (rsum == 0) return area::B;
            if (rsum == 1) return signedI <= signedK ? area::A : area::C;
            if (rsum == -1) return signedI >= signedK ? area::A : area::C;
        }
    }

    // Similar reason to sameTypeA
    return area::B;
}

area sameTypeC(const rgn& region, const int64_t rsum, const double signedI, const double signedJ) {
    switch (region) {
        case (rgn::ppm): {
            if (rsum == 1) return area::C;
            if (rsum == 0) return signedI >= signedJ ? area::A : area::B;
            if (rsum == 2) return signedI <= signedJ ? area::A : area::B;
        }

        case (rgn::mmp): {
            if (rsum == -1) return area::C;
            if (rsum == 0) return signedI <= signedJ ? area::A : area::B;
            if (rsum == -2) return signedI >= signedJ ? area::A : area::B;
        }

        default: {
            if (rsum == 0) return area::C;
            if (rsum == 1) return signedI <= signedJ ? area::A : area::B;
            if (rsum == -1) return signedI >= signedJ ? area::A : area::B;
        }
    }

    // I return err here because it indicates "error" in my switch statement; I do not return 'C' because, as I understand 
    // my code, this return should never happen. Thus, if it does, I think it better to investigate why rather than just 
    // return 'C' now.
    return area::err;
}

area minRegion(const double signedI, const double signedJ, const double signedK) {
    const double minimum { std::min({signedI, signedJ, signedK}) };
    return minimum == signedI ? area::A : minimum == signedJ ? area::B : area::C;
}

area maxRegion(const double signedI, const double signedJ, const double signedK) {
    const double maximum { std::max({signedI, signedJ, signedK}) };
    return maximum == signedI ? area::A : maximum == signedJ ? area::B : area::C;
}

area differentType(const rgn& region, const int64_t rsum, const double signedI, const double signedJ, const double signedK) {
    const std::array<rgn, 3> regions { rgn::pmp, rgn::ppm, rgn::mpp };
    if (std::find(regions.begin(), regions.end(), region) != regions.end()) {
        if (rsum == 0) return maxRegion(signedI, signedJ, signedK);
        if (rsum == 1) return minRegion(signedI, signedJ, signedK);
    }

    if (rsum == 0) return minRegion(signedI, signedJ, signedK);
    if (rsum == -1) return maxRegion(signedI, signedJ, signedK);

    // Same reasoning as sameTypeC
    return area::err;
}

area getResultantType(const OmegaPoint& x, const OmegaPoint& y, const OmegaPoint& s, int64_t rsum) {
    area xtype { getType(x) };
    area ytype { getType(y) };
    double signedI { signedFractionalPart(s.i) };
    double signedJ { signedFractionalPart(s.j) };
    double signedK { signedFractionalPart(s.k) };
    rgn region { Omega::getRegion(s) };

    if (xtype != ytype) return differentType(region, rsum, signedI, signedJ, signedK);

    if (xtype == area::A) return sameTypeA(region, rsum, signedJ, signedK);
    else if (xtype == area::B) return sameTypeB(region, rsum, signedI, signedK);
    else if (xtype == area::C) return sameTypeC(region, rsum, signedI, signedJ);

    // This can happen *if and only if* none of the data members in x are integers
    return area::err;
}

void aboveRight(OmegaPoint& vec) {
    while (vec.i != 0 && vec.j != 0 && vec.k != 0) {
        --vec.i; ++vec.j;
    }
}

void aboveLeft(OmegaPoint& vec) {
    while (vec.i != 0 && vec.j != 0 && vec.k != 0) {
        --vec.k; ++vec.j;
    }
}

void belowRight(OmegaPoint& vec) {
    while (vec.i != 0 && vec.j != 0 && vec.k != 0) {
        --vec.j; ++vec.k;
    }
}

void belowLeft(OmegaPoint& vec) {
    while (vec.i != 0 && vec.j != 0 && vec.k != 0) {
        --vec.j; ++vec.i;
    }
}

const std::string placementRelativeToIdentity(const OmegaPoint& vec) {
    std::string toReturn;
    vec.i > 0 ? toReturn += "R" : toReturn += "L";
    vec.j < 0 ? toReturn += "A" : toReturn += "B";
    return toReturn;
}

std::array<OmegaPoint, 2> primaryDecomposeAlgorithm(OmegaPoint& vecFromOrigin) {
    OmegaPoint a { vecFromOrigin };
    const std::string placement { placementRelativeToIdentity(a) };
    if (placement == "RA") aboveRight(a);
    else if (placement == "LA") aboveLeft(a);
    else if (placement == "RB") belowRight(a);
    else if (placement == "LB") belowLeft(a);
    else {
        std::cerr << "Invalid placement for vector " << vecFromOrigin << std::endl;
        exit(1);
    }

    // This sucks but that's my fault
    // TODO: fix this shit
    //
    // Later me: I don't know why this sucks, but it works so I'm not touching it
    const OmegaPoint b { Omega::vectorSubtraction(vecFromOrigin, a) };

    std::array<OmegaPoint, 2> toReturn { a, b };
    return toReturn;
}

double Omega::componentSum(const OmegaPoint& m) {
    return double(m.i + m.j + m.k);
}

rgn Omega::getRegion(const OmegaPoint& s) {
    double sum { componentSum(s) };
    int64_t iSign { regionSign(s.i, sum) };
    int64_t jSign { regionSign(s.j, sum) };
    int64_t kSign { regionSign(s.k, sum) };

    switch (iSign + jSign + kSign) {
        case (3): 
            return rgn::ppp;
        case (1): {
            if (iSign == -1) return rgn::mpp;
            if (jSign == -1) return rgn::pmp;
            return rgn::ppm;
        }
        default: {
            if (iSign == 1) return rgn::pmm;
            if (jSign == 1) return rgn::mpm;
            return rgn::mmp;
        }
    }
}

CartesianPoint Omega::omegaToCartesian(const OmegaPoint& m) {
    double x { 0.5 * std::sqrt(3)*(m.i - m.k ) };
    double y { 0.5 * ( m.i - 2*m.j + m.k) };

    return CartesianPoint { x, y };
}

OmegaPoint Omega::vectorAddition(const OmegaPoint& x, const OmegaPoint& y) {
    OmegaPoint s { (x.i + y.i), (x.j + y.j), (x.k + y.k) };
    int64_t rsum { Rsum(s) };

    switch (getResultantType(x, y, s, rsum)) {
        case area::A: 
            {
                double addedI { fractionalPart(x.i) + fractionalPart(y.i) };
                double i { s.i - addedI };
                double j { s.j - addedI };
                double k { s.k - addedI };
                OmegaPoint r { i, j, k };
                double sum { componentSum(r) };
                // The paper states this step as being ">" and "<". I suspect this is wrong, as I am getting exactly = 2,
                // and exactly = 2 is not within our bounds. I believe these should be ">=" and "<=" respectively
                //
                // Later me: I really wish I gave an example but I didn't and that's very disappointing. It could have 
                // been very instructive! But they were probably integer vectors ? I dunno, it probably wouldn't be too 
                // hard to figure it out, though.
                if (sum >= 2) { --r.i; --r.j; --r.k; }
                else if (sum <= -2) { ++r.i; ++r.j; ++r.k; }
                return r;
            }
        case area::B:
            {
                double addedJ { fractionalPart(x.j) + fractionalPart(y.j) };
                double i { s.i - addedJ };
                double j { s.j - addedJ };
                double k { s.k - addedJ };
                OmegaPoint r { i, j, k };
                double sum { componentSum(r) };
                if (sum >= 2) { --r.i; --r.j; --r.k; }
                else if (sum <= -2) { ++r.i; ++r.j; ++r.k; }
                return r;
            }
        case area::C:
            {
                double addedK { fractionalPart(x.k) + fractionalPart(y.k) };
                double i { s.i - addedK };
                double j { s.j - addedK };
                double k { s.k - addedK };
                OmegaPoint r { i, j, k };
                double sum { componentSum(r) };
                if (sum >= 2) { --r.i; --r.j; --r.k; }
                else if (sum <= -2) { ++r.i; ++r.j; ++r.k; }
                return r;
            }
        case area::err:
            std::cerr << "Invalid area (somewhere) when adding vectors " << x << " and " << y << std::endl;
            exit(1);
    }

}

OmegaPoint Omega::vectorSubtraction(const OmegaPoint& x, const OmegaPoint& y) {
    OmegaPoint yOpposite { -1*y.i, -1*y.j, -1*y.k };
    return vectorAddition(x, yOpposite);
}

const std::array<OmegaPoint, 2> Omega::decomposeIntVector(const OmegaPoint& midpoint) {
    assert(componentSum(midpoint) == 1 || componentSum(midpoint) == -1);

    if (componentSum(midpoint) < 0) {
        OmegaPoint edgePoint { vectorSubtraction(midpoint, translation) };
        return primaryDecomposeAlgorithm(edgePoint);
    }

    else {
        // GUESS WHAT ANOTHER FREAKING EDGECASE EXCEPTION YIPPEEEEEEEE I LOVE THIS SO MUCH
        if (midpoint == OmegaPoint{ 1, -1, 1 }) {
            return {{
                    { 0, -1, 0 }, { 0, 0, 0 }
            }};
        }

        // this is so dogshit i wanna throw up
        OmegaPoint midpointBelow { vectorSubtraction(midpoint, translation) };
        OmegaPoint edgePoint { vectorSubtraction(midpointBelow, translation) };

        // HARDCODED EDGECASE BECAUSE THIS SHIT MAKES ME WANNA DIE
        if (midpoint.j == 0) {
            return {{
                midpointBelow, {0, 0, 0}
            }};
        }

        auto firstArray { primaryDecomposeAlgorithm(edgePoint) };

        // MORE HARDCODED EDGECASE!
        if (firstArray[1] == OmegaPoint { 0, 0, 0 } && firstArray[0].j != 0) {
            firstArray[0] = vectorAddition(firstArray[0], translation);
            return firstArray;
        }

        OmegaPoint translatedB { vectorAddition(firstArray[1], translation) };

        const std::array<OmegaPoint, 2> toReturn { firstArray[0], translatedB };

        return toReturn;
    }
}

double Omega::dotProduct(const OmegaPoint& x, const OmegaPoint& y) {
    CartesianPoint xCart { omegaToCartesian(x) };
    CartesianPoint yCart { omegaToCartesian(y) };
    return xCart.x*yCart.x + xCart.y*yCart.y;
}

double Omega::magnitude(const OmegaPoint& point) {
    const CartesianPoint cart { omegaToCartesian(point) };
    return std::hypot(cart.x, cart.y);
}

OmegaPoint operator+(const OmegaPoint& x, const OmegaPoint& y) {
    return Omega::vectorAddition(x, y);
}

OmegaPoint operator-(const OmegaPoint& x, const OmegaPoint& y) {
    return Omega::vectorSubtraction(x, y);
}

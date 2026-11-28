#include "shadowGenerators.hpp"

bool ShadowGenerator::isInShadow(const OmegaPoint& point) {
    return std::find(shadowAsPoints.begin(), shadowAsPoints.end(), point) != shadowAsPoints.end();
}

bool ShadowGenerator::isInMerge(const OmegaPoint& point) {
    return std::find(toMerge.begin(), toMerge.end(), point) != toMerge.end();
}

void ShadowGenerator::getAccessibleRegions(std::array<rgn, 3>& arr, const DecompArray& decomp, const OmegaPoint& point) {
    rgn pointRegion { Omega::getRegion(point) };
    arr[0] = pointRegion;
    arr[2] = rgn::null;
    if (decomp[0] != nullPoint && decomp[1] != nullPoint) {
        arr[1] = rgn::null;
        return;
    }

    switch (pointRegion) {
    
        case (rgn::pmm): {
            arr[1] = rgn::ppm;
            if (point == OmegaPoint{1, 0, 0}) arr[2] = rgn::mpm;
            break;
        }

        case (rgn::ppm): {
            arr[1] = rgn::mpm;
            break;
        }

        case (rgn::mpp): {
            arr[1] = rgn::mpm;
            break;
        }

        case (rgn::mmp): {
            arr[1] = rgn::mpp;
            if (point == OmegaPoint{0, 0, 1}) arr[2] = rgn::mpm;
            break;
        }

        case (rgn::pmp): {
            
            // We want to find the orientation of the point with respect to the identity, so we can check by finding the x cord in cartesian and checking pos/neg.
            // Since the conversion for the x cord is sqrt(3)/2 (i - k), we can throw out the constant as it doesnt say anything about sign, so 
            // i - k > 0 <=> i > k => right; i - k < 0 <=> i < k => left
            if (point.i > point.k) {
                arr[1] = rgn::pmm;
                break;
            }

            else if (point.i < point.k) {
                arr[1] = rgn::mmp;
                break;
            }

            // If this executes, it means cartesian x == 0, so the point must be (0, -1, 0), which can join with either of the following regions
            else {
                arr[1] = rgn::mmp;
                arr[2] = rgn::pmm;
                break;
            }
        }

        default: {
            std::cerr << "Invalid region in getAccessibleRegions for vector " << point << std::endl;
            exit(EXIT_FAILURE);
        }
    }
}

bool ShadowGenerator::joinCompatible(const std::array<rgn, 3>& xArray, const std::array<rgn, 3>& yArray) {
    for (auto i : xArray) {
        if (i == rgn::null) continue;
        if (std::find(yArray.begin(), yArray.end(), i) != yArray.end()) return true;
    }
    return false;
}

void ShadowGenerator::getDirection(const OmegaPoint& x, std::array<dir, 2>& dirArr) {
    dirArr[1] = dir::N;
    switch (Omega::getRegion(x)) {
        case (rgn::mmp): dirArr[0] = dir::L; break;
        case (rgn::pmm): dirArr[0] = dir::R; break;
        case (rgn::mpp): dirArr[0] = dir::LD; break;
        case (rgn::ppm): dirArr[0] = dir::RD; break;
        case (rgn::pmp): {
            if (x.i > x.k ) dirArr[0] = dir::RU;
            else if (x.i < x.k) dirArr[0] = dir::LU;
            else if (x != translation) {
                dirArr[0] = dir::RU;
                dirArr[1] = dir::LU;
            }
            else dirArr[0] = dir::N;

            break;
        }
        default: {
            std::cerr << "Invalid region in getDirection for vector " << x << std::endl;
            exit(EXIT_FAILURE);
        }
    }

    if (x == OmegaPoint{0, 0, 1}) {
        dirArr[1] = dir::LD;
    }

    else if (x == OmegaPoint{1, 0, 0}) {
        dirArr[1] = dir::RD;
    }
}

const OmegaPoint* ShadowGenerator::max(const OmegaPoint* x, const OmegaPoint* y) {
    return Omega::magnitude(*x) >= Omega::magnitude(*y) ? x : y;
}

bool ShadowGenerator::directionalCompatible(const std::array<dir, 2>& firstDirArr, const std::array<dir, 2>& secondDirArr) {
    for (auto i : firstDirArr) {
        if (i == dir::N) continue;

        if (std::find(secondDirArr.begin(), secondDirArr.end(), i) != secondDirArr.end()) return true;
    }

    return false;
}

OmegaPoint ShadowGenerator::estimatePoint(const PointInfo& x, const PointInfo& y) {
    // TODO: reconsider this entire dogshit
    //
    // i reconsidered and now its worse.
    // 
    // i re-reconsidered it and i think its better now smiles
    
    std::vector<const DecompInfo*> yChoices { &y.decomp[0], &y.decomp[1] };
    
    const DecompInfo& firstPossibleX { x.decomp[0] };
    auto firstPossibleY { std::find_if(y.decomp.begin(), y.decomp.end(), [this, &x](auto&& y) { return directionalCompatible(x.decomp[0].dirs, y.dirs); })};

    const DecompInfo* secondPossibleX { &x.decomp[1] };
    const DecompInfo* secondPossibleY {};

    auto tempVarIdk { std::find(yChoices.begin(), yChoices.end(), firstPossibleY) };
    if (tempVarIdk != yChoices.end()) {
        yChoices.erase(tempVarIdk);
        secondPossibleY = yChoices[0];
    }

    else {
        secondPossibleY = std::find_if(y.decomp.begin(), y.decomp.end(), [this, &x](auto&& y) { return directionalCompatible(x.decomp[1].dirs, y.dirs); });
    }

    const OmegaPoint* firstFinal {};
    const OmegaPoint* secondFinal {};

    if (firstPossibleY == y.decomp.end()) {
        firstFinal = &firstPossibleX.point;
    }

    else {
        firstFinal = max(&firstPossibleX.point, &(firstPossibleY->point));
    }

    if (secondPossibleY == y.decomp.end()) {
        secondFinal = &(secondPossibleX->point);
    }

    else {
        secondFinal = max(&(secondPossibleX->point), &(secondPossibleY->point));
    }

    return *firstFinal + *secondFinal + translation;
}

void ShadowGenerator::checkOvershooting(OmegaPoint& estimate) {
    switch(Omega::getRegion(estimate)) {
        case (rgn::pmp): {
            if (Omega::componentSum(estimate) == 1) {
                --estimate.i;
                --estimate.k;
            }
            break;
        }

        case (rgn::mpp): {
            if (Omega::componentSum(estimate) == 1) {
                --estimate.j;
                --estimate.k;
            }
            break;
        }

        case (rgn::ppm): {
            if (Omega::componentSum(estimate) == 1) {
                --estimate.i;
                --estimate.j;
            }
            break;
        }

        case (rgn::mmp): {
            if (Omega::componentSum(estimate) == -1) {
                ++estimate.i;
                ++estimate.j;
            }
            break;
        }

        case (rgn::mpm): {
            if (Omega::componentSum(estimate) == -1) {
                ++estimate.i;
                ++estimate.k;
            }
            break;
        }

        case (rgn::pmm): {
            if (Omega::componentSum(estimate) == -1) {
                ++estimate.j;
                ++estimate.k;
            }
            break;
        }

        default: break;
    }
}

void ShadowGenerator::checkSides(OmegaPoint& estimate) {
    switch (Omega::getRegion(estimate)) {
        case (rgn::pmp): {
            if (estimate.k == 0) {
                ++estimate.i;
                break;
            }

            else if (estimate.i == 0) {
                ++estimate.k;
                break;
            }

            ++estimate.j;
            break;
        }

        case (rgn::ppm): {
            ++estimate.k;
            break;
        }

        case (rgn::mpp): {
            ++estimate.i;
            break;
        }

        case (rgn::pmm): {
            ++estimate.i;
            break;
        }

        case (rgn::mpm): {
            ++estimate.j;
            break;
        }

        case (rgn::mmp): {
            ++estimate.k;
            break;
        }

        case (rgn::ppp): {
            ++estimate.j;
            break;
        }

        case (rgn::null): {
            std::cerr << "Invalid region for point " << estimate << " in checkSides" << std::endl;
            exit(EXIT_FAILURE);
        }
    }
}

void ShadowGenerator::joinOperation() {
    auto focusPoint { toJoin.back() };
    toJoin.pop_back();
    for (auto i { shadowAsPoints.begin() + 1}; i != shadowAsPoints.end(); ++i) {
        if (!joinCompatible(focusPoint->accessibleRegions, i->accessibleRegions)) continue;

        auto possibleJoinPoint { estimatePoint(*focusPoint, *i) };

        if (Omega::componentSum(possibleJoinPoint) == 0) {
            checkSides(possibleJoinPoint);
        }

        if (possibleJoinPoint == i->point || possibleJoinPoint == focusPoint->point) continue;

        checkOvershooting(possibleJoinPoint);

        if (!isInShadow(possibleJoinPoint) && !isInMerge(possibleJoinPoint)) {
            toMerge.push_back(PointInfo { possibleJoinPoint, &getAccessibleRegions, &getDirection });
        }
    }

}

const OmegaPoint ShadowGenerator::reflectA(const OmegaPoint& point) {
    return OmegaPoint{-1*point.i, -1*point.k, -1*point.j};
}

const OmegaPoint ShadowGenerator::reflectB(const OmegaPoint& point) {
    return OmegaPoint { -1*point.k + 1, -1*point.j - 2, -1*point.i+ 1 };
}

const OmegaPoint ShadowGenerator::reflectC(const OmegaPoint& point) {
    return OmegaPoint { -1*point.j, -1*point.i, -1*point.k };
}

const OmegaPoint ShadowGenerator::reflection(const OmegaPoint& point, const char plane) {
    switch (plane) {
        case ('A'): {
            return reflectA(point);
        }

        case ('B'): {
            return reflectB(point);
        }

        case ('C'): {
            return reflectC(point);
        }

        default: {
            std::cerr << plane << ": Invalid plane for point " << point << " in reflection." << std::endl;
            exit(EXIT_FAILURE);
        }
    }
}

void ShadowGenerator::reflectionOperation() {
    auto focusPoint { toReflect.back() };
    toReflect.pop_back();
    std::string_view reflections { reflectionsByRegion[focusPoint->region] };
    if (((focusPoint->point).j == 0 && Omega::componentSum(focusPoint->point) == 1) || ((focusPoint->point).j == -1 && Omega::componentSum(focusPoint->point) == -1)) {
        if (focusPoint->region == rgn::pmm) reflections = "C";
        else if (focusPoint->region == rgn::mmp) reflections = "A";
        else {
            std::cerr << "In reflection operation: strange region for point " << focusPoint << std::endl;
            exit(EXIT_FAILURE);
        }
    }

    for (auto i : reflections) {
        OmegaPoint reflected { reflection(focusPoint->point, i) };
        if (!isInShadow(reflected) && !isInMerge(reflected)) {
            toMerge.push_back(PointInfo { reflected, &getAccessibleRegions, &getDirection });
        }
        if (reflected == OmegaPoint{2, 0, -1}) continue;
    }
}

const std::vector<PointInfo>& ShadowGenerator::getShadowAsPoints() {
    return shadowAsPoints;
}

const std::vector<std::string>& ShadowGenerator::getShadowAsWords() {
    shadowAsWords.reserve(shadowAsPoints.size());
    for (auto i : shadowAsPoints) {
        shadowAsWords.push_back(group.omegaPointToWord(i));
    }
    return shadowAsWords;
}

void ShadowGenerator::addPoints(const std::vector<OmegaPoint>& points) {
    std::size_t offset { shadowAsPoints.size() };
    for (auto i : points) {
        shadowAsPoints.push_back(PointInfo { i, &getAccessibleRegions, &getDirection });
    }
    for (std::size_t i = offset; i < shadowAsPoints.size(); ++i) {
        toJoin.push_back(&shadowAsPoints[i]);
        toReflect.push_back(&shadowAsPoints[i]);
    }
}

void ShadowGenerator::addPoints(const std::vector<std::string>& words) {
    shadowAsPoints.reserve(4 + words.size());
    for (auto i : words) {
        OmegaPoint wordAsPoint { group.wordToOmegaPoint(i) };
        shadowAsPoints.push_back(PointInfo {wordAsPoint, &getAccessibleRegions, &getDirection});
        toJoin.push_back(&shadowAsPoints.back());
        toReflect.push_back(&shadowAsPoints.back());
    }
}

void ShadowGenerator::generateShadow() {
    std::size_t offset;
    while (toJoin.size() != 0 || toReflect.size() != 0) {
        while (toJoin.size() != 0) {
            joinOperation();
        }
        offset = shadowAsPoints.size();
        shadowAsPoints.insert(shadowAsPoints.end(), toMerge.begin(), toMerge.end());
        for (std::size_t i = offset; i < shadowAsPoints.size(); ++i) {
            toJoin.push_back(&shadowAsPoints[i]);
            toReflect.push_back(&shadowAsPoints[i]);
        }
        toMerge.clear();
        
        while (toReflect.size() != 0) {
            reflectionOperation();
        }
        offset = shadowAsPoints.size();
        shadowAsPoints.insert(shadowAsPoints.end(), toMerge.begin(), toMerge.end());
        for (std::size_t i = offset; i < shadowAsPoints.size(); ++i) {
            toJoin.push_back(&shadowAsPoints[i]);
            toReflect.push_back(&shadowAsPoints[i]);
        }
        toMerge.clear();
    }
}

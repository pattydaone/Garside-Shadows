#include "groups.hpp"

char A2Tilde::moveRegionA(OmegaPoint& point) {
    if (Omega::componentSum(point) > 0) { --point.j; --point.k; }
    else { ++point.j; ++point.k; }
    std::swap(generatorRegions[area::B], generatorRegions[area::C]);
    return generatorRegions[area::A];
}

char A2Tilde::moveRegionB(OmegaPoint& point) {
    if (Omega::componentSum(point) > 0) { --point.i; --point.k; }
    else { ++point.i; ++point.k; }
    std::swap(generatorRegions[area::A], generatorRegions[area::C]);
    return generatorRegions[area::B];
}

char A2Tilde::moveRegionC(OmegaPoint& point) {
    if (Omega::componentSum(point) > 0) { --point.i; --point.j; }
    else { ++point.i; ++point.j; }
    std::swap(generatorRegions[area::A], generatorRegions[area::B]);
    return generatorRegions[area::C];
}

void A2Tilde::pathFind(OmegaPoint& startAt, const std::string_view& path, const OmegaPoint& endAt, std::string& word) { 
    int pathIndex { 0 };
    while (startAt != endAt) {
        switch (path[pathIndex]) {
            case 'A': { word += moveRegionA(startAt); break; }
            case 'B': { word += moveRegionB(startAt); break; }
            case 'C': { word += moveRegionC(startAt); break; }
        } 
        pathIndex = !pathIndex;
    }
}

std::string A2Tilde::determinePath(const OmegaPoint& point) {
    if (Omega::componentSum(point) > 0) {
        if ((point + OmegaPoint{-1, 1, -1}).k == 0) return "BA";
        else return "BC";
    }

    else {
        if ((point + OmegaPoint{0, 1, 0}).k == 0) return "BA";
        else return "BC";
    }
}

void A2Tilde::resetGeneratorRegions() {
    generatorRegions = templateGeneratorRegions;
}

std::string A2Tilde::omegaPointToWord(const OmegaPoint& point) {
    resetGeneratorRegions();
    std::string word {};
    OmegaPoint start { 0, -1, 0 };
    const rgn region { Omega::getRegion(point) };
    const auto& path { pathByRegion.at(region) };
    auto decomposedVector { Omega::decomposeIntVector(point) };
    decomposedVector[0] = (decomposedVector[0] + OmegaPoint{0, -1, 0});

    // More hacky fixing because edgecases are so fun!!!!!!!!!!!!!!!!!!!!!
    if (decomposedVector[1] == nullPoint) {
        switch (region) {
            case (rgn::ppm): {
                pathFind(start, "CB", decomposedVector[0], word);
                return word;
            }
                             
            case (rgn::mpp): {
                pathFind(start, "AB", decomposedVector[0], word);
                return word;
            }

            case (rgn::pmp): {
                pathFind(start, determinePath(decomposedVector[0]), decomposedVector[0], word);
                return word;
            }

            default: break;
        }
    }

    pathFind(start, path[0], decomposedVector[0], word);
    pathFind(start, path[1], point, word);


    return word;
}

std::string A2Tilde::omegaPointToWord(const PointInfo& info) {
    resetGeneratorRegions();
    std::string word {};
    OmegaPoint start { 0, -1, 0 };
    const rgn region { Omega::getRegion(info.point) };
    const auto& path { pathByRegion.at(region) };
    OmegaPoint translatedDecomp { (info.decomp[0].point + OmegaPoint{0, -1, 0}) };

    if (info.decomp[1].point == nullPoint) {
        switch (region) {
            case (rgn::ppm): {
                pathFind(start, "CB", translatedDecomp, word);
                return word;
            }
                             
            case (rgn::mpp): {
                pathFind(start, "AB", translatedDecomp, word);
                return word;
            }

            case (rgn::pmp): {
                pathFind(start, determinePath(translatedDecomp), translatedDecomp, word);
                return word;
            }

            default: break;
        }
    }

    pathFind(start, path[0], translatedDecomp, word);
    pathFind(start, path[1], info.point, word);


    return word;
}

OmegaPoint A2Tilde::wordToOmegaPoint(const std::string_view word) {
    resetGeneratorRegions();
    OmegaPoint point { 0, -1, 0 };
    for (auto i : word) {
        auto it { std::find_if(generatorRegions.begin(), generatorRegions.end(), [&i](auto&& it) -> bool { return it.second == i; }) };
        switch (it -> first) {
            case area::A: { moveRegionA(point); break; }
            case area::B: { moveRegionB(point); break; }
            case area::C: { moveRegionC(point); break; }
            case area::err: {
                std::cerr << "Invalid area in wordToOmegaPoint" << std::endl;
                exit(1);
            }
        }
    }
    return point;
}

std::string A2Tilde::reduceWord(const std::string& word) {
    return omegaPointToWord(wordToOmegaPoint(word));
}

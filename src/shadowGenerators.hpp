#ifndef SHADOW_GENERATORS_HPP
#define SHADOW_GENERATORS_HPP

#include <algorithm>
#include <cstddef>
#include <vector>
#include <string>
#include <string_view>
#include <unordered_map>
#include "omega.hpp"
#include "constants.hpp"
#include "groups.hpp"
#include "pointInfo.hpp"

class ShadowGenerator {
    using DecompArray = std::array<OmegaPoint, 2>;

    const OmegaPoint identity { 0, -1, 0 };
    A2Tilde group {};
    std::vector<std::string> shadowAsWords;
    std::vector<PointInfo> shadowAsPoints{{
            { 0, -1, 0, &getAccessibleRegions, &getDirection }, 
            { 1, -1, 1, &getAccessibleRegions, &getDirection }, 
            { 0, 0, 1, &getAccessibleRegions, &getDirection }, 
            { 1, 0, 0, &getAccessibleRegions, &getDirection }
    }};
    std::vector<PointInfo> toMerge {};
    std::vector<PointInfo*> toJoin {
        &shadowAsPoints[1], &shadowAsPoints[2], &shadowAsPoints[3]
    };
    std::vector<PointInfo*> toReflect {};

    std::unordered_map<rgn, std::string_view> reflectionsByRegion;
    char constA;
    char constB;
    char constC;

    bool isInShadow(const OmegaPoint& point);

    bool isInMerge(const OmegaPoint& point);

    static void getAccessibleRegions(std::array<rgn, 3>& arr, const DecompArray& decomp, const OmegaPoint& point);

    bool joinCompatible(const std::array<rgn, 3>& xArray, const std::array<rgn, 3>& yArray);

    static void getDirection(const OmegaPoint& x, std::array<dir, 2>& dirArr);

    const OmegaPoint* max(const OmegaPoint* x, const OmegaPoint* y);

    bool directionalCompatible(const std::array<dir, 2>& firstDirArr, const std::array<dir, 2>& secondDirArr);

    OmegaPoint estimatePoint(const PointInfo& x, const PointInfo& y);

    void checkOvershooting(OmegaPoint& estimate);

    void checkSides(OmegaPoint& estimate);

    void joinOperation();

    const OmegaPoint reflectA(const OmegaPoint& point);

    const OmegaPoint reflectB(const OmegaPoint& point);

    const OmegaPoint reflectC(const OmegaPoint& point);

    const OmegaPoint reflection(const OmegaPoint& point, const char plane);

    void reflectionOperation();

public:
    ShadowGenerator() 
        : reflectionsByRegion { {rgn::pmp, "B"}, {rgn::mpm, "AC"}, {rgn::mpp, "A"},
                                {rgn::ppm, "C"}, {rgn::mmp, "AB"}, {rgn::pmm, "BC"} }
        , constA {'u'}
        , constB {'s'}
        , constC {'t'} {}

    // TODO: fix this
    ShadowGenerator(const std::unordered_map<area, char>& userDefinedGeneratorRegions) 
        : group { userDefinedGeneratorRegions }
        , reflectionsByRegion { {rgn::pmp, std::to_string(userDefinedGeneratorRegions.at(area::B))}, 
                                {rgn::mpm, std::to_string(userDefinedGeneratorRegions.at(area::C)) + userDefinedGeneratorRegions.at(area::A)},
                                {rgn::mpp, std::to_string(userDefinedGeneratorRegions.at(area::A))},
                                {rgn::ppm, std::to_string(userDefinedGeneratorRegions.at(area::C))},
                                {rgn::mmp, std::to_string(userDefinedGeneratorRegions.at(area::B)) + userDefinedGeneratorRegions.at(area::A)},
                                {rgn::pmm, std::to_string(userDefinedGeneratorRegions.at(area::B)) + userDefinedGeneratorRegions.at(area::C)} }
        , constA { userDefinedGeneratorRegions.at(area::A) }
        , constB { userDefinedGeneratorRegions.at(area::B) }
        , constC { userDefinedGeneratorRegions.at(area::C) } {}

    friend void joinTests();

    friend void joinTestsProblemPoints();

    friend void firstReflectionTests();

    friend void shadowGenerationTests(const std::vector<OmegaPoint>& points);

    const std::vector<PointInfo>& getShadowAsPoints();

    const std::vector<std::string>& getShadowAsWords();

    void addPoints(const std::vector<OmegaPoint>& points);

    void addPoints(const std::vector<std::string>& words);

    void generateShadow();
};

#endif

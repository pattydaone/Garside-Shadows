#ifndef GROUPS_HPP
#define GROUPS_HPP

#include <algorithm>
#include <string>
#include <string_view>
#include <unordered_map>
#include <array>
#include "omega.hpp"
#include "constants.hpp"
#include "pointInfo.hpp"

using DecompArray = std::array<OmegaPoint, 2>;

class A2Tilde {
    const std::unordered_map<area, char> templateGeneratorRegions;
    std::unordered_map<area, char> generatorRegions;

    const std::unordered_map<rgn, std::array<std::string_view, 2>> pathByRegion {
        {rgn::pmp, {"BC", "BA"}},
        {rgn::pmm, {"CA", "BA"}},
        {rgn::ppm, {"CA", "CB"}},
        {rgn::mpm, {"CB", "AB"}},
        {rgn::mpp, {"AC", "AB"}},
        {rgn::mmp, {"AC", "BC"}}
    };

    char moveRegionA(OmegaPoint& point);

    char moveRegionB(OmegaPoint& point);

    char moveRegionC(OmegaPoint& point);

    void pathFind(OmegaPoint& startAt, const std::string_view& path, const OmegaPoint& endAt, std::string& word);

    std::string determinePath(const OmegaPoint& point);

    void resetGeneratorRegions();

public:
    A2Tilde()
        : templateGeneratorRegions {{
                {area::B, 's'}, {area::C, 't'}, {area::A, 'u'}
        }}
        , generatorRegions { templateGeneratorRegions } {}

    A2Tilde(const std::unordered_map<area, char>& userDefinedGeneratorRegions) 
        : templateGeneratorRegions { userDefinedGeneratorRegions }
        , generatorRegions { userDefinedGeneratorRegions } {}


    std::string omegaPointToWord(const OmegaPoint& point);

    std::string omegaPointToWord(const PointInfo& info);

    OmegaPoint wordToOmegaPoint(const std::string_view word);

    std::string reduceWord(const std::string& word);
};

#endif

#include <iostream>
#include <cassert>
#include "constants.hpp"
#include "omega.hpp"
#include "groups.hpp"
#include "shadowGenerators.hpp"

using OmegaInt = OmegaPoint<int, int, int>;
using DecompArray = std::array<OmegaInt, 2>;

inline std::ostream& operator<<(std::ostream& out, rgn region) {
    switch (region) {
        case (rgn::mmp): {
            out << "(-, -, +)";
            return out;
        }

        case (rgn::mpm): {
            out << "(-, +, -)";
            return out;
        }

        case (rgn::mpp): {
            out << "(-, +, +)";
            return out;
        }

        case (rgn::pmm): {
            out << "(+, -, -)";
            return out;
        }

        case (rgn::pmp): {
            out << "(+, -, +)";
            return out;
        }

        case (rgn::ppm): {
            out << "(+, +, -)";
            return out;
        }
        
        case (rgn::ppp): {
            out << "(+, +, +)";
            return out;
        }

        default: {
            out << "erm what the flip";
            return out;
        }
    }
}

const std::array<OmegaInt, 36> comprehensiveTestingPointsArray {{
        {4, -3, 0}, {3, -4, 0}, {3, -3, 1}, {2, -4, 1}, {2, -3, 2},
        {1, -4, 2}, {1, -3, 3}, {0, -4, 3}, {0, -3, 4}, {-1, -3, 3},
        {0, -2, 3}, {-1, -2, 2}, {-1, -1, 3}, {-2, -1, 2}, {-1, 0, 2},
        {-2, 0, 1}, {-2, 1, 2}, {-3, 1, 1}, {-2, 2, 1}, {-3, 2, 0},
        {-2, 3, 0}, {-2, 2, -1}, {-1, 3, -1}, {-1, 2, -2}, {0, 3, -2},
        {0, 2, -3}, {1, 2, -2}, {1, 1, -3}, {2, 1, -2}, {1, 0, -2},
        {2, 0, -1}, {2, -1, -2}, {3, -1, -1}, {2, -2, -1}, {3, -2, 0},
        {3, -3, -1}
}};

const std::array<OmegaInt, 36> comprehensiveTestingPointsArrayReflectedA {{
        {-4, 0, 3}, {-3, 0, 4}, {-3, -1, 3}, {-2, -1, 4}, {-2, -2, 3},
        {-1, -2, 4}, {-1, -3, 3}, {0, -3, 4}, {0, -4, 3}, {1, -3, 3},
        {0, -3, 2}, {1, -2, 2}, {1, -3, 1}, {2, -2, 1}, {1, -2, 0},
        {2, -1, 0}, {2, -2, -1}, {3, -1, -1}, {2, -1, -2}, {3, 0, -2},
        {2, 0, -3}, {2, 1, -2}, {1, 1, -3}, {1, 2, -2}, {0, 2, -3},
        {0, 3, -2}, {-1, 2, -2}, {-1, 3, -1}, {-2, 2, -1}, {-1, 2, 0},
        {-2, 1, 0}, {-2, 2, 1}, {-3, 1, 1}, {-2, 1, 2}, {-3, 0, 2},
        {-3, 1, 3}

}};

const std::array<OmegaInt, 36> comprehensiveTestingPointsArrayReflectedB {{
        {1, 1, -3}, {1, 2, -2}, {0, 1, -2}, {0, 2, -1}, {-1, 1, -1},
        {-1, 2, 0}, {-2, 1, 0}, {-2, 2, 1}, {-3, 1, 1}, {-2, 1, 2},
        {-2, 0, 1}, {-1, 0, 2}, {-2, -1, 2}, {-1, -1, 3}, {-1, -2, 2},
        {0, -2, 3}, {-1, -3, 3}, {0, -3, 4}, {0, -4, 3}, {1, -4, 4},
        {1, -5, 3}, {2, -4, 3}, {2, -5, 2}, {3, -4, 2}, {3, -5, 1},
        {4, -4, 1}, {3, -4, 0}, {4,-3, 0}, {3, -3, -1}, {3, -2, 0},
        {2, -2, -1}, {3, -1, -1}, {2, -1, -2}, {2, 0, -1}, {1, 0, -2},
        {2, 1, -2}
}};

const std::array<OmegaInt, 36> comprehensiveTestingPointsArrayReflectedC {{
        {3, -4, 0}, {4, -3, 0}, {3, -3, -1}, {4, -2, -1}, {3, -2, -2},
        {4, -1, -2}, {3, -1, -3}, {4, 0, -3}, {3, 0, -4}, {3, 1, -3},
        {2, 0, -3}, {2, 1, -2}, {1, 1, -3}, {1, 2, -2}, {0, 1, -2},
        {0, 2, -1}, {-1, 2, -2}, {-1, 3, -1}, {-2, 2, -1}, {-2, 3, 0},
        {-3, 2, 0}, {-2, 2, 1}, {-3, 1, 1}, {-2, 1, 2}, {-3, 0, 2},
        {-2, 0, 3}, {-2, -1, 2}, {-1, -1, 3}, {-1, -2, 2}, {0, -1, 2},
        {0, -2, 1}, {1, -2, 2}, {1, -3, 1}, {2, -2, 1}, {2, -3, 0},
        {3, -3, 1}
}};

const std::array<std::string, 36> comprehensiveTestingWordsArray {{
        "tstustu", "stustu", "stust", "sutust", "sutus", 
        "sutsus", "sutsu", "sutsut", "usutsut", "usutsu",
        "usuts", "usut", "ustut", "ustu", "ust",
        "usts", "ustsu", "ustsut", "utsut", "utsuts",
        "tutsuts", "tutsut", "tustsut", "tustsu", "tustusu",
        "tustus", "tustu", "tsustu", "tsust", "tsus",
        "tsu", "tsut", "tsutu", "tstu", "tstus",
        "tstust"
}};

std::vector<OmegaInt> comprehensiveTestingPointsVector {{
        {4, -3, 0}, {3, -4, 0}, {3, -3, 1}, {2, -4, 1}, {2, -3, 2},
        {1, -4, 2}, {1, -3, 3}, {0, -4, 3}, {0, -3, 4}, {-1, -3, 3},
        {0, -2, 3}, {-1, -2, 2}, {-1, -1, 3}, {-2, -1, 2}, {-1, 0, 2},
        {-2, 0, 1}, {-2, 1, 2}, {-3, 1, 1}, {-2, 2, 1}, {-3, 2, 0},
        {-2, 3, 0}, {-2, 2, -1}, {-1, 3, -1}, {-1, 2, -2}, {0, 3, -2},
        {0, 2, -3}, {1, 2, -2}, {1, 1, -3}, {2, 1, -2}, {1, 0, -2},
        {2, 0, -1}, {2, -1, -2}, {3, -1, -1}, {2, -2, -1}, {3, -2, 0},
        {3, -3, -1}
}};

std::vector<OmegaInt> expectedShadow {{
        {0, -1, 0}, {1, -1, 1}, {0, 0, 1}, {1, 0, 0}, {4, -3, 0}, {3, -4, 0}, {3, -3, 1},
        {2, -4, 1}, {2, -3, 2}, {1, -4, 2}, {1, -3, 3}, {0, -4, 3}, {0, -3, 4}, {-1, -3, 3},
        {0, -2, 3}, {-1, -2, 2}, {-1, -1, 3}, {-2, -1, 2}, {-1, 0, 2}, {-2, 0, 1},
        {-2, 1, 2}, {-3, 1, 1}, {-2, 2, 1}, {-3, 2, 0}, {-2, 3, 0}, {-2, 2, -1}, {-1, 3, -1},
        {-1, 2, -2}, {0, 3, -2}, {0, 2, -3}, {1, 2, -2}, {1, 1, -3}, {2, 1, -2}, {1, 0, -2},
        {2, 0, -1}, {2, -1, -2}, {3, -1, -1}, {2, -2, -1}, {3, -2, 0}, {3, -3, -1}, {4, -2, -1},
        {5, -3, -1}, {2, 1, -4}, {2, 0, -3}, {1, 2, -4}, {-2, 5, -2}, {-1, 4, -2}, {-2, 4, -1},
        {-4, 2, 1}, {-4, 1, 2}, {-3, 0, 2}, {-1, -3, 5}, {-1, -2, 4}, {2, -6, 3}, {1, -5, 3}, 
        {2, -5, 2}, {3, -6, 2}, {3, -5, 1}, {2, 2, -5}, {-2, -2, 5}, {4, -1, -2}, {-5, 2, 2},
        {-2, -1, 4}, {2, -3, 0}, {2, -2, 1}, {1, -3, 1}, {1, -2, 2}, {0, -2, 1}, {0, -1, 2},
        {-2, 0, 3}, {3, 0, -2}, {2, -1, 0}, {1, -2, 0}, {0, -3, 2}, {-2, 1, 0}, {-1, 2, 0},
        {-1, 1, -1}, {0, 2, -1}, {0, 1, -2}, {6, -3, -2}, {5, -2, -2}, {-2, -3, 6}, {3, -7, 3},
        {-5, 1, 3}, {3, 0, -4}, {3, 1, -5}, {1, 1, -1}, {-1, 1, 1}, {1, -1, -1}, {-1, -1, 1},
        {-1, 0, 0}, {0, 1, 0}, {0, 0, -1}, {-3, -1, 3}, {3, -1, -3}, {-4, 0, 3}, {-6, 2, 3}, 
        {3, 2, -6}
}};

template<typename I, typename J, typename K, typename II, typename JJ, typename KK>
bool compare(const OmegaPoint<I, J, K>& v1, const OmegaPoint<II, JJ, KK>& v2) {
    if ((v1.i - v2.i) > 0.0001) return false;
    if ((v1.j - v2.j) > 0.0001) return false;
    if ((v1.k - v2.k) > 0.0001) return false;
    return true;
}

void vectorAdditionTests() {
    std::cout << "Vector addition tests" << std::endl;
    {
        const OmegaPoint<double, int, double> v1 { 1.577, -2, 0.423 };
        const OmegaPoint<double, int, double> v2 { 1.005, 0, -1.305 };
        std::cout << "Test 1: " << v1 << " + " << v2 << std::endl;
        const OmegaPoint<double, double, double> expected { 2.582, -2, -0.882 };
        const OmegaPoint<double, double, double> actual = v1 + v2;
        assert( compare(expected, actual) );
    }

    {
        const OmegaPoint<double, double, int> v1 { 1.155, -1.423, 0 };
        const OmegaPoint<double, int, double> v2 { 0.808, 0, -0.808 };
        std::cout << "Test 2: " << v1 << " + " << v2 << std::endl;
        const OmegaPoint<double, double, double> expected { 2, -1.386, -0.771 };
        const OmegaPoint<double, double, double> actual = v1 + v2;
        assert( compare(expected, actual) );
    }

    {
        const OmegaPoint<int, double, double> v1 { 1, -0.735, -0.270 };
        const OmegaPoint<int, double, double> v2 { 1, -0.966, -0.732 };
        std::cout << "Test 3: " << v1 << " + " << v2 << std::endl;
        const OmegaPoint<double, double, double> expected { 2.002, -1.699, -1 };
        const OmegaPoint<double, double, double> actual = v1 + v2;
        assert( compare(expected, actual) );
    }
    
    {
        const OmegaInt v1 { 3, -4, 0 };
        const OmegaInt v2 { 0, -1, 0 };
        std::cout << "Test 4: " << v1 << " + " << v2 << std::endl;
        const OmegaPoint<int, int, int> expected { 4, -4, 1 };
        const OmegaPoint<int, int, int> actual = v1 + v2;
        assert( compare(expected, actual) );
    }
    std::cout << std::endl;
}

template<typename I1, typename I2, typename J1, typename J2, typename K1, typename K2>
void manualVectorAdditionTest(const OmegaPoint<I1, J1, K1>& v1, const OmegaPoint<I2, J2, K2>& v2, const std::string& message) {
    std::cout << "Evaluating " << v1 << " + " << v2 << "(" << message << ")" << '\n';
    std::cout << v1 + v2 << '\n';
}

void vectorDecompositionTests() {
    std::cout << "Decomposition tests" << std::endl;
    for (auto i : comprehensiveTestingPointsArray) {
        std::cout << "Decomposing vector " << i << std::endl;
        auto decomposed { Omega::decomposeIntVector(i) };
        OmegaInt added { decomposed[0] + decomposed[1] };
        assert((i - added) == translation);
    }
    std::cout << std::endl;
}

void manualDecompositionTest(const OmegaInt& point) {
    std::cout << "Decomposing vector " << point << '\n';
    auto decomposed { Omega::decomposeIntVector(point) };
    std::cout << "A: " << decomposed[0] << '\n';
    std::cout << "B: " << decomposed[1] << '\n';
    std::cout << "Added: " << decomposed[0] + decomposed[1] << '\n';
}

void A2TildeTests() {
    std::cout << "Testing point to word and back to point" << std::endl;
    A2Tilde group {};
    
    for (int i = 0; i < 36; ++i) {
        std::cout << "Testing point " << comprehensiveTestingPointsVector[i] << std::endl;
        std::string word { group.omegaPointToWord(comprehensiveTestingPointsVector[i]) };
        assert( word == comprehensiveTestingWordsArray[i] );
        OmegaInt point { group.wordToOmegaPoint(word) };
        assert( compare(point, comprehensiveTestingPointsVector[i]) );
    }

    OmegaInt point { group.wordToOmegaPoint("stustsu") };
    OmegaInt expected { 3, -4, 2 };
    assert( compare(point, expected) );
    std::cout << std::endl;
}

void A2TildeProblemPoints() {
    std::cout << "Testing problem point to word and back to point" << std::endl;
    A2Tilde group {};
    std::array<OmegaInt, 4> problemPoints {{
            {-2, -1, 2}, {-1, 0, 2}, {2, 0, -1}, {2, -1, -2}
    }};
    std::array<std::string, 4> problemPointsAsWords {{
            "ustu", "ust", "tsu", "tsut"
    }};

    for (int i = 0; i < 4; ++i) {
        std::cout << "Testing point " << problemPoints[i] << std::endl;
        std::string word { group.omegaPointToWord(problemPoints[i]) };
        assert( word == problemPointsAsWords[i] );
        OmegaInt point { group.wordToOmegaPoint(word) };
        assert( compare(point, problemPoints[i]) );
    }
    std::cout << std::endl;
}

void firstReflectionTests() {
    std::cout << "Running reflection tests." << std::endl;
    ShadowGenerator generator;
    for (int i = 0; i < comprehensiveTestingPointsArray.size(); ++i) {
        std::cout << "Testing point " << comprehensiveTestingPointsArray[i] << std::endl;
        OmegaInt pointA { generator.reflectA(comprehensiveTestingPointsArray[i]) };
        assert( compare(pointA, comprehensiveTestingPointsArrayReflectedA[i]) );

        OmegaInt pointB { generator.reflectB(comprehensiveTestingPointsArray[i]) };
        assert( compare(pointB, comprehensiveTestingPointsArrayReflectedB[i]) );

        OmegaInt pointC { generator.reflectC(comprehensiveTestingPointsArray[i]) };
        assert( compare(pointC, comprehensiveTestingPointsArrayReflectedC[i]) );
    }
    std::cout << std::endl;
}

void shadowGenerationTests(const std::vector<OmegaInt>& points) {
    std::cout << "Testing shadow generation" << std::endl;
    ShadowGenerator generator;
    generator.addPoints(points);
    generator.generateShadow();

    int expected_size = 98;
    assert( generator.shadowAsPoints.size() == expected_size );

    for (int i = 0; i < generator.shadowAsPoints.size(); ++i) {
        std::cout << "Comparing point " << generator.shadowAsPoints[i].point << std::endl;
        assert( compare(generator.shadowAsPoints[i].point, expectedShadow[i]) );
    }
    std::cout << std::endl;
}

int main() {
    vectorAdditionTests();
    vectorDecompositionTests();
    A2TildeTests();
    A2TildeProblemPoints();
    firstReflectionTests();
    shadowGenerationTests(comprehensiveTestingPointsVector);
    std::cout << "All tests passed!" << std::endl;
    return 0;
}

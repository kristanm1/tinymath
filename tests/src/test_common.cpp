#include "tinytest/bundle.hpp"

#include "tinymath/common.hpp"

using namespace tinymath;

TINYTEST_BUNDLE(common);

TINYTEST_TEST(common, radians_degrees)
{
    float degree[6] = { 123.4f, 87.123f, -253.4f, -43.88f, 123.6f, -77.82f };

    for (int i = 0; i < 6; i++)
    {
        float r = radians(degree[i]);
        float d = degrees(r);
        TINYTEST_REQUIRE(approxEqual(d, degree[i], 1e-4f));
    }
}

TINYTEST_TEST(common, approxEqual)
{
    TINYTEST_REQUIRE(tinymath::approxEqual(1.0f, 1.0f + 6e-5f, 1e-4f));
    TINYTEST_REQUIRE(!tinymath::approxEqual(1.0f, 1.0f + 6e-4f, 1e-4f));
}

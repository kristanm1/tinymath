#include "tinytest/bundle.hpp"

#include "tinymath/common.hpp"
#include "tinymath/vector4.hpp"

using namespace tinymath;

using Vector4f = Vector4<float>;

TINYTEST_BUNDLE(vector4);

TINYTEST_TEST(vector4, ctor)
{
    Vector4f a(1, 2, 3, 4);
    Vector4f b = Vector4f::point(2, 3, 4);
    Vector4f c = Vector4f::direction(2, 3, 4);

    TINYTEST_REQUIRE(a.x == 1 && a.y == 2 && a.z == 3 && a.w == 4);
    TINYTEST_REQUIRE(b.x == 2 && b.y == 3 && b.z == 4 && b.w == 1);
    TINYTEST_REQUIRE(c.x == 2 && c.y == 3 && c.z == 4 && c.w == 0);
}

TINYTEST_TEST(vector4, copy_ctor)
{
    Vector4f a(1, 2, 3, 4);
    Vector4f b = a;

    TINYTEST_REQUIRE(a == b);
}

TINYTEST_TEST(vector4, operator_eq_neq)
{
    Vector4f a(1, 2, 3, 4);

    TINYTEST_REQUIRE(a == Vector4f(1, 2, 3, 4) && a != Vector4f(1, 2, 3, 5));
}

TINYTEST_TEST(vector4, approxEqual)
{
    Vector4f a(1, 2, 3, 4);
    Vector4f b(7e-5f, 2e-5f, 4e-5f, 4e-5f);
    Vector4f c(7e-5f, 2e-5f, 4e-5f, 4e-4f);

    TINYTEST_REQUIRE(a.approxEqual(a + b, 1e-4f) && !a.approxEqual(a + c, 1e-4f));
}

TINYTEST_TEST(vector4, operator_unary_minus)
{
    TINYTEST_REQUIRE(-Vector4f(1, 2, 3, 4) == Vector4f(-1, -2, -3, -4));
}

TINYTEST_TEST(vector4, operator_plus)
{
    Vector4f a(1, 2, 3, 4);
    Vector4f b(2, 3, 4, 5);
    Vector4f c(3, 5, 7, 9);

    TINYTEST_REQUIRE(c.approxEqual(a + b));
    TINYTEST_REQUIRE(c.approxEqual(a += b));
    TINYTEST_REQUIRE(c.approxEqual(a));
}

TINYTEST_TEST(vector4, operator_minus)
{
    Vector4f a(1, 2, 3, 4);
    Vector4f b(2, 3, 4, 5);
    Vector4f c(-1, -1, -1, -1);

    TINYTEST_REQUIRE(c.approxEqual(a - b));
    TINYTEST_REQUIRE(c.approxEqual(a -= b));
    TINYTEST_REQUIRE(c.approxEqual(a));
}

TINYTEST_TEST(vector4, operator_star)
{
    Vector4f a(1, 2, 3, 4);
    Vector4f b(2, 4, 6, 8);
    
    TINYTEST_REQUIRE((a * 2).approxEqual(2 * a));
    TINYTEST_REQUIRE(b.approxEqual(a *= 2));
    TINYTEST_REQUIRE(b.approxEqual(a));
}

TINYTEST_TEST(vector4, operator_slash)
{
    Vector4f a(1, 2, 3, 4);
    Vector4f b(2, 4, 6, 8);

    TINYTEST_REQUIRE((a * 2).approxEqual(a / 0.5f));
    TINYTEST_REQUIRE(b.approxEqual(a /= 0.5f));
    TINYTEST_REQUIRE(b.approxEqual(a));
}

TINYTEST_TEST(vector4, dot3)
{
    Vector4f a(1, 2, 3, 4);
    Vector4f b(1, 1, 1, 1);

    TINYTEST_REQUIRE(approxEqual(a.dot3(b), 6.0f));
    TINYTEST_REQUIRE(approxEqual(b.dot3(a), 6.0f));
}

TINYTEST_TEST(vector4, dot4)
{
    Vector4f a(1, 2, 3, 4);
    Vector4f b(1, 1, 1, 1);

    TINYTEST_REQUIRE(approxEqual(a.dot4(b), 10.0f));
    TINYTEST_REQUIRE(approxEqual(b.dot4(a), 10.0f));
}

TINYTEST_TEST(vector4, cross3)
{
    Vector4f a = Vector4f::direction(1, 2, 3);
    Vector4f b = Vector4f::direction(1, 1, 1);

    TINYTEST_REQUIRE(a.cross3(b).approxEqual(Vector4f::direction(-1,  2, -1)));
    TINYTEST_REQUIRE(b.cross3(a).approxEqual(Vector4f::direction( 1, -2,  1)));
}

TINYTEST_TEST(vector4, length3)
{
    TINYTEST_REQUIRE(approxEqual(Vector4f::point(2, 3, 6).length3(), 7.0f));
}

TINYTEST_TEST(vector4, length4)
{
    TINYTEST_REQUIRE(approxEqual(Vector4f(1, 2, 4, 10).length4(), 11.0f));
}

TINYTEST_TEST(vector4, distance3)
{
    Vector4f a = Vector4f::point(2, 3, 6);
    Vector4f b = Vector4f::point(5, 7, 1);

    TINYTEST_REQUIRE(approxEqual(a.distance3(b), (a - b).length3()));
}

TINYTEST_TEST(vector4, distance4)
{
    Vector4f a = Vector4f(2, 3, 6, 9);
    Vector4f b = Vector4f(5, 7, 1, 8);

    TINYTEST_REQUIRE(approxEqual(a.distance4(b), (a - b).length4()));
}

TINYTEST_TEST(vector4, normalize3)
{
    TINYTEST_REQUIRE(approxEqual(Vector4f::point(2, 3, 6).normalize3().length3(), 1.0f));
}

TINYTEST_TEST(vector4, normalize4)
{
    TINYTEST_REQUIRE(approxEqual(Vector4f(1, 2, 4, 10).normalize4().length4(), 1.0f));
}

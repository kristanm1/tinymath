#include "tinytest/bundle.hpp"

#include "tinymath/common.hpp"
#include "tinymath/quaternion.hpp"
#include "tinymath/vector4.hpp"

#include "constants.hpp"

using namespace tinymath;

using Vector4f = Vector4<float>;
using Matrix4f = Matrix4<float>;
using Quaternionf = Quaternion<float>;

TINYTEST_BUNDLE(quaternion);

TINYTEST_TEST(quaternion, ctor)
{
    Quaternionf a;
    TINYTEST_REQUIRE(a.w == 0);
    TINYTEST_REQUIRE(a.imaginary() == Vector4f());

    Quaternionf b(1, 2, 3, 4);
    TINYTEST_REQUIRE(b.w == 1);
    TINYTEST_REQUIRE(b.imaginary() == Vector4f::direction(2, 3, 4));

    Quaternionf c = Quaternionf::scalar(1);
    TINYTEST_REQUIRE(c.w == 1);
    TINYTEST_REQUIRE(c.imaginary() == Vector4f::direction(0, 0, 0));
    
    Quaternionf d = Quaternionf::pure(1, 2, 3);
    TINYTEST_REQUIRE(d.w == 0);
    TINYTEST_REQUIRE(d.imaginary() == Vector4f::direction(1, 2, 3));
    
    Quaternionf e(d.imaginary());
    TINYTEST_REQUIRE(e.w == 0);
    TINYTEST_REQUIRE(e.imaginary() == d.imaginary());
    
    Quaternionf f(b.w, b.imaginary());
    TINYTEST_REQUIRE(f.w == b.w);
    TINYTEST_REQUIRE(f.imaginary() == b.imaginary());
}

TINYTEST_TEST(quaternion, copy_ctor)
{
    Quaternionf a(1, 2, 3, 4);
    Quaternionf b = a;

    TINYTEST_REQUIRE(a == b);
}

TINYTEST_TEST(quaternion, operator_eq_neq)
{
    Quaternionf a(1, 2, 3, 4);

    TINYTEST_REQUIRE(a == a);
    TINYTEST_REQUIRE(a != Quaternionf(1, 2, 3, 5));
}

TINYTEST_TEST(quaternion, approxEqual)
{
    Quaternionf a(1, 2, 3, 4);

    Quaternionf b(7e-5f, 2e-5f, 4e-5f, 4e-5f);
    TINYTEST_REQUIRE(a.approxEqual(a + b, 1e-4f));

    Quaternionf c(7e-5f, 2e-5f, 4e-5f, 4e-4f);
    TINYTEST_REQUIRE(!a.approxEqual(a + c, 1e-4f));
}

TINYTEST_TEST(quaternion, operator_unary_minus)
{
    TINYTEST_REQUIRE(-Quaternionf(1, 2, 3, 4) == Quaternionf(-1, -2, -3, -4));
}

TINYTEST_TEST(quaternion, operator_plus)
{
    Quaternionf a(1, 2, 3, 4);
    Quaternionf b(2, 3, 4, 5);
    Quaternionf c(3, 5, 7, 9);

    TINYTEST_REQUIRE(c.approxEqual(a + b));
    TINYTEST_REQUIRE(c.approxEqual(a += b));
    TINYTEST_REQUIRE(c.approxEqual(a));
}

TINYTEST_TEST(quaternion, operator_minus)
{
    Quaternionf a(1, 2, 3, 4);
    Quaternionf b(2, 3, 4, 5);
    Quaternionf c(-1, -1, -1, -1);

    TINYTEST_REQUIRE(c.approxEqual(a - b));
    TINYTEST_REQUIRE(c.approxEqual(a -= b));
    TINYTEST_REQUIRE(c.approxEqual(a));
}

TINYTEST_TEST(quaternion, operator_star)
{
    Quaternionf a(1, 2, 3, 4);
    TINYTEST_REQUIRE((a * 2).approxEqual(2 * a));
    TINYTEST_REQUIRE((a * 2).approxEqual(Quaternionf(2, 4, 6, 8)));
    
    Quaternionf b(5, 6, 7, 8);
    TINYTEST_REQUIRE(Quaternionf(
            (a.w * b.w) - (a.imaginary().dot3(b.imaginary())),
            (a.w * b.imaginary()) + (b.w * a.imaginary()) + (a.imaginary().cross3(b.imaginary()))
        ).approxEqual(a * b));
    
    Quaternionf c(2, 4, 6, 8);
    TINYTEST_REQUIRE(c.approxEqual(a *= 2));
    TINYTEST_REQUIRE(c.approxEqual(a));
}

TINYTEST_TEST(quaternion, operator_slash)
{
    Quaternionf a(1, 2, 3, 4);
    Quaternionf b(2, 4, 6, 8);

    TINYTEST_REQUIRE((a * 2).approxEqual(a / 0.5f));
    TINYTEST_REQUIRE(b.approxEqual(a /= 0.5f));
    TINYTEST_REQUIRE(b.approxEqual(a));
}

TINYTEST_TEST(quaternion, conjugate)
{
    TINYTEST_REQUIRE(Quaternionf(1, 2, 3, 4).conjugate() == Quaternionf(1, -2, -3, -4));
}

TINYTEST_TEST(quaternion, length)
{
    TINYTEST_REQUIRE(approxEqual(Quaternionf(1, 2, 4, 10).length(), 11.0f));

    Quaternionf a(1, 2, 3, 4);
    TINYTEST_REQUIRE(approxEqual((a * a).length(), a.length() * a.length()));
}

TINYTEST_TEST(quaternion, normalize)
{
    TINYTEST_REQUIRE(approxEqual(Quaternionf(1, 2, 4, 10)
        .normalize().length(), 1.0f));;
}

TINYTEST_TEST(quaternion, inverse)
{
    Quaternionf a(1, 2, 3, 4);
    
    TINYTEST_REQUIRE((a * a.inverse()).approxEqual(Quaternionf::scalar(1)));
}

TINYTEST_TEST(quaternion, rotate)
{
    Quaternionf a = Quaternionf::rotor(fPI / 2, Vector4f::unitY());
    TINYTEST_REQUIRE(a.rotate(Vector4f::point(1, 1, 1))
        .approxEqual(Vector4f::point(1, 1, -1)));
    
    Quaternionf b = Quaternionf::rotor(fPI / 2, Vector4f::unitX());
    TINYTEST_REQUIRE(b.rotate(Vector4f::point(1, 1, -1))
        .approxEqual(Vector4f::point(1, 1, 1)));
    
    TINYTEST_REQUIRE((b * a).rotate(Vector4f::point(1, 1, 1))
        .approxEqual(Vector4f::point(1, 1, 1)));

    TINYTEST_REQUIRE(Quaternionf::rotor(fPI / 2, Vector4f::unitZ())
        .rotate(Vector4f::point(1, 1, 1))
        .approxEqual(Vector4f::point(-1, 1, 1)));
    
    Vector4f v = Vector4f::point(1, 2, 3);
    TINYTEST_REQUIRE(Quaternionf::rotor(fPI, Vector4f::unitY()).rotate(
            Quaternionf::rotor(fPI / 2, Vector4f::unitY()).rotate(v))
        .approxEqual(Quaternionf::rotor(3 * fPI / 2, Vector4f::unitY()).rotate(v)));
    
    float angles[6] = { 27.0f, 107.0f, -43.0f, 217.89f, -199.6f, 289.0f };
    Vector4f vectors[6][3] = {
        { Vector4f::direction( 1.23f, -2.77f,  3.08f).normalize3(),
            Vector4f::point( 1.56f, -2.41f,  3.03f),
            Vector4f::point( 1.41674f, -2.32394f ,  3.16461f) },
        { Vector4f::direction( 5.93f,  2.71f, -2.54f).normalize3(),
            Vector4f::point(-0.89f,  2.93f, -7.23f),
            Vector4f::point( 1.89083f,  6.816f   ,  3.40834f) },
        { Vector4f::direction(-1.85f, -3.19f, -3.02f).normalize3(),
            Vector4f::point( 7.01f, -1.23f, -4.84f),
            Vector4f::point( 3.32725f,  3.20052f , -7.26393f) },
        { Vector4f::direction(-3.77f,  2.67f, -1.77f).normalize3(),
            Vector4f::point(-6.51f,  3.83f,  1.71f),
            Vector4f::point(-5.01887f,  0.942307f, -5.82204f) },
        { Vector4f::direction( 2.31f,  5.03f,  4.37f).normalize3(),
            Vector4f::point( 3.52f, -4.04f, -6.46f),
            Vector4f::point(-7.66791f, -2.69176f , -2.09788f) },
        { Vector4f::direction(-4.71f,  9.29f, -7.28f).normalize3(),
            Vector4f::point(-5.43f, -7.17f, -1.69f),
            Vector4f::point( 3.84925f, -5.79804f , -5.94272f) },
    };
    for (int i = 0; i < 6; i++)
        TINYTEST_REQUIRE(vectors[i][2].approxEqual(
            Quaternionf::rotor(radians(angles[i]), vectors[i][0]).rotate(vectors[i][1])));

}

TINYTEST_TEST(quaternion, angleAxis)
{
    float angles[6] = { 27.0f, 107.0f, -43.0f, 217.89f, -199.6f, 289.0f };
    Vector4f axes[6] = {
        Vector4f::direction( 1.23f, -2.77f,  3.08f).normalize3(),
        Vector4f::direction( 5.93f,  2.71f, -2.54f).normalize3(),
        Vector4f::direction(-1.85f, -3.19f, -3.02f).normalize3(),
        Vector4f::direction(-3.77f,  2.67f, -1.77f).normalize3(),
        Vector4f::direction( 2.31f,  5.03f,  4.37f).normalize3(),
        Vector4f::direction(-4.71f,  9.29f, -7.28f).normalize3(),
    };

    for (int i = 0; i < 6; i++)
    {
        float    tAngle = angles[i];
        Vector4f tAxis  = axes[i];
        if (tAngle < 0)
        {
            tAngle = -angles[i];
            tAxis  = -axes[i];
        }
        else if (tAngle > 180.0f)
        {
            tAngle = 360.0f - angles[i];
            tAxis  = -axes[i];
        }

        Quaternionf q = Quaternionf::rotor(radians(tAngle), tAxis);

        float    angle = degrees(q.angle());
        Vector4f axis  = q.axis();

        TINYTEST_REQUIRE(approxEqual(angle, tAngle, 1e-4f));
        TINYTEST_REQUIRE(axis.approxEqual(tAxis, 1e-4f));
    }
}

TINYTEST_TEST(quaternion, toMatrix)
{
    Quaternionf a = Quaternionf::rotor(fPI / 2, Vector4f::direction(0, 1, 0));
    TINYTEST_REQUIRE((a.matrix() * Vector4f::point(1, 1, 1))
        .approxEqual(Vector4f::point(1, 1, -1)));
    
    Quaternionf b = Quaternionf::rotor(fPI / 2, Vector4f::direction(1, 0, 0));
    TINYTEST_REQUIRE((b.matrix() * Vector4f::point(1, 1, -1))
        .approxEqual(Vector4f::point(1, 1, 1)));
    
    TINYTEST_REQUIRE(((b * a).matrix() * Vector4f::point(1, 1, 1))
        .approxEqual(Vector4f::point(1, 1, 1)));

    Quaternionf c = Quaternionf::rotor(fPI / 7, Vector4f::direction(1, 2, 3).normalize3());
    Vector4f v    = Vector4f::point(1.3f, 4.5f, -4.2f);
    TINYTEST_REQUIRE((c.matrix() * v).approxEqual(c.rotate(v)));

    float angles[6] = { 27.0f, 107.0f, -43.0f, 217.89f, -199.6f, 289.0f };
    Vector4f vectors[6][3] = {
        { Vector4f::direction( 1.23f, -2.77f,  3.08f).normalize3(),
            Vector4f::point( 1.56f, -2.41f,  3.03f),
            Vector4f::point( 1.41674f, -2.32394f ,  3.16461f) },
        { Vector4f::direction( 5.93f,  2.71f, -2.54f).normalize3(),
            Vector4f::point(-0.89f,  2.93f, -7.23f),
            Vector4f::point( 1.89083f,  6.816f   ,  3.40834f) },
        { Vector4f::direction(-1.85f, -3.19f, -3.02f).normalize3(),
            Vector4f::point( 7.01f, -1.23f, -4.84f),
            Vector4f::point( 3.32725f,  3.20052f , -7.26393f) },
        { Vector4f::direction(-3.77f,  2.67f, -1.77f).normalize3(),
            Vector4f::point(-6.51f,  3.83f,  1.71f),
            Vector4f::point(-5.01887f,  0.942307f, -5.82204f) },
        { Vector4f::direction( 2.31f,  5.03f,  4.37f).normalize3(),
            Vector4f::point( 3.52f, -4.04f, -6.46f),
            Vector4f::point(-7.66791f, -2.69176f , -2.09788f) },
        { Vector4f::direction(-4.71f,  9.29f, -7.28f).normalize3(),
            Vector4f::point(-5.43f, -7.17f, -1.69f),
            Vector4f::point( 3.84925f, -5.79804f , -5.94272f) },
    };

    for (int i = 0; i < 6; i++)
        TINYTEST_REQUIRE(vectors[i][2].approxEqual(
            Quaternionf::rotor(radians(angles[i]), vectors[i][0]).matrix() * vectors[i][1]));
}

TINYTEST_TEST(quaternion, unit_quaternion)
{
    Quaternionf a(1, 2, 3, 4);
    a.normalize();

    TINYTEST_REQUIRE(approxEqual(a.length(), 1.0f));
    TINYTEST_REQUIRE(a.conjugate().approxEqual(a.inverse()));
}

TINYTEST_TEST(quaternion, scalar_quaternion)
{
    Quaternionf a(1, 2, 3, 4);
    Quaternionf b = a + a.conjugate();

    TINYTEST_REQUIRE(b.approxEqual(b.conjugate()));
}

TINYTEST_TEST(quaternion, vector_quaternion)
{
    Quaternionf a(1, 2, 3, 4);
    Quaternionf b = a - a.conjugate();

    TINYTEST_REQUIRE((-b).approxEqual(b.conjugate()));
}

TINYTEST_TEST(quaternion, dot_product)
{
    Vector4f va(1, 2, 3, 4);
    Vector4f vb(5, 6, 7, 8);

    Quaternionf qa(va.x, va.y, va.z, va.w);
    Quaternionf qb(vb.x, vb.y, vb.z, vb.w);
    
    TINYTEST_REQUIRE(approxEqual(va.dot4(vb),
        (((qa * qb.conjugate()) + (qb * qa.conjugate())) / 2).w));
}

TINYTEST_TEST(quaternion, cross_product)
{
    Vector4f a = Vector4f::direction(1, 2, 3);
    Vector4f b = Vector4f::direction(4, 5, 6);

    Quaternionf c = Quaternionf::pure(a.x, a.y, a.z);
    Quaternionf d = Quaternionf::pure(b.x, b.y, b.z);
    
    TINYTEST_REQUIRE(a.cross3(b).approxEqual((((c * d) - (d * c)) / 2).imaginary()));
}

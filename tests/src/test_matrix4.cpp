#include "tinytest/bundle.hpp"

#include "tinymath/matrix4.hpp"

#include "constants.hpp"

using namespace tinymath;

using Vector4f = Vector4<float>;
using Matrix4f = Matrix4<float>;

TINYTEST_BUNDLE(matrix4);

TINYTEST_TEST(matrix4, ctor)
{
    Matrix4f A;
    Matrix4f B;
    for (int i = 0; i < 16; i++)
    {
        TINYTEST_REQUIRE(A[i] == 0.0f);
        B[i] = static_cast<float>(i + 1);
    }
    
    TINYTEST_REQUIRE(Matrix4f({
        1,  2,  3,  4,
        5,  6,  7,  8,
        9, 10, 11, 12,
        13, 14, 15, 16
    }) == B);
}

TINYTEST_TEST(matrix4, copy_ctor)
{
    Matrix4f A{};
    for (int i = 0; i < 16; i++)
        A[i] = static_cast<float>(i + 1);
    
    Matrix4f B = A;
    for (int i = 0; i < 16; i++)
        TINYTEST_REQUIRE(B[i] == A[i]);
}

TINYTEST_TEST(matrix4, operator_eq_neq)
{
    Matrix4f A{};
    for (int i = 0; i < 16; i++)
        A[i] = static_cast<float>(i + 1);
    
    Matrix4f B = A;
    TINYTEST_REQUIRE(A == B);

    B[15] = 17;
    TINYTEST_REQUIRE(A != B);
}

TINYTEST_TEST(matrix4, approxEqual)
{
    Matrix4f A({1, 2, 3, 4, 5, 6, 7, 8});

    Matrix4f B({7e-5f, 2e-5f, 4e-5f, 4e-5f});
    TINYTEST_REQUIRE(A.approxEqual(A + B, 1e-4f));

    Matrix4f C({7e-5f, 2e-5f, 4e-5f, 4e-4f});
    TINYTEST_REQUIRE(!A.approxEqual(A + C, 1e-4f));
}

TINYTEST_TEST(matrix4, operator_unary_minus)
{
    Matrix4f A{};
    Matrix4f B{};
    for (int i = 0; i < 16; i++)
    {
        A[i] = static_cast<float>(i + 1);
        B[i] = -A[i];
    }

    TINYTEST_REQUIRE((-A).approxEqual(B));
}

TINYTEST_TEST(matrix4, operator_plus)
{
    Matrix4f A{};
    Matrix4f B{};
    for (int i = 0; i < 16; i++)
    {
        A[i] = static_cast<float>(i + 1);
        B[i] = 100 * static_cast<float>(i + 1);
    }

    Matrix4f C = A + B;
    Matrix4f D = B + A;
    for (int i = 0; i < 16; i++)
        TINYTEST_REQUIRE(approxEqual(C[i], D[i]) &&
            approxEqual(C[i], 101.0f * static_cast<float>(i + 1)));
    
    TINYTEST_REQUIRE(C.approxEqual(A += B));
    TINYTEST_REQUIRE(C.approxEqual(A));
}

TINYTEST_TEST(matrix4, operator_minus)
{
    Matrix4f A{};
    Matrix4f B{};
    for (int i = 0; i < 16; i++)
    {
        A[i] = static_cast<float>(i + 1);
        B[i] = 100 * static_cast<float>(i + 1);
    }

    Matrix4f C = A - B;
    Matrix4f D = B - A;
    for (int i = 0; i < 16; i++)
        TINYTEST_REQUIRE(approxEqual(C[i], (-99.0f) * static_cast<float>(i + 1)) &&
            approxEqual(D[i], ( 99.0f) * static_cast<float>(i + 1)));
    
    TINYTEST_REQUIRE(C.approxEqual(A -= B));
    TINYTEST_REQUIRE(C.approxEqual(A));
}

TINYTEST_TEST(matrix4, operator_star)
{
    Matrix4f A{};
    Matrix4f B{};
    for (int i = 0; i < 16; i++)
    {
        A[i] = static_cast<float>(i + 1);
        B[i] = static_cast<float>(i + 17);
    }

    Matrix4f C = A * B;
    TINYTEST_REQUIRE(Matrix4f({
        250,  260,  270,  280,
        618,  644,  670,  696,
        986, 1028, 1070, 1112,
        1354, 1412, 1470, 1528 }).approxEqual(C));

    Matrix4f D = B * A;
    TINYTEST_REQUIRE(Matrix4f({
        538, 612,  686,  760,
        650, 740,  830,  920,
        762, 868,  974, 1080,
        874, 996, 1118, 1240 }).approxEqual(D));
    
    TINYTEST_REQUIRE(D.approxEqual(B *= A));
    TINYTEST_REQUIRE(D.approxEqual(B));
    
    Vector4f a(1, 2, 3, 4);
    Vector4f b(90, 100, 110, 120);
    TINYTEST_REQUIRE(b.approxEqual(a * A));
    TINYTEST_REQUIRE(Vector4f(30, 70, 110, 150).approxEqual(A * a));

    TINYTEST_REQUIRE(b.approxEqual(a *= A));
    TINYTEST_REQUIRE(b.approxEqual(a));

    Matrix4f E = 2 * A;
    Matrix4f F = A * 2;
    for (int i = 0; i < 16; i++)
        TINYTEST_REQUIRE(approxEqual(E[i], F[i]) &&
            approxEqual(E[i], 2.0f * static_cast<float>(i + 1)));
    
    TINYTEST_REQUIRE(F.approxEqual(A *= 2));
    TINYTEST_REQUIRE(F.approxEqual(A));
}

TINYTEST_TEST(matrix4, operator_slash)
{
    Matrix4f A{};
    for (int i = 0; i < 16; i++)
        A[i] = static_cast<float>(i + 1);
    
    Matrix4f B = A / 2;
    for (int i = 0; i < 16; i++)
        TINYTEST_REQUIRE(approxEqual(A[i] / 2, B[i]));
    
    TINYTEST_REQUIRE(B.approxEqual(A /= 2));
    TINYTEST_REQUIRE(B.approxEqual(A));
}

TINYTEST_TEST(matrix4, transpose)
{
    Matrix4f A{};
    for (int i = 0; i < 16; i++)
        A[i] = static_cast<float>(i + 1);
    
    Matrix4f B = A;

    A.transpose();
    TINYTEST_REQUIRE(Matrix4f({
        1, 5,  9, 13,
        2, 6, 10, 14,
        3, 7, 11, 15,
        4, 8, 12, 16
    }) == A);

    TINYTEST_REQUIRE(B == A.transpose());
}

TINYTEST_TEST(matrix4, identity)
{
    TINYTEST_REQUIRE(Matrix4f({
        1, 0, 0, 0,
        0, 1, 0, 0,
        0, 0, 1, 0,
        0, 0, 0, 1
    }) == Matrix4f::identity());
}

TINYTEST_TEST(matrix4, translation)
{
    TINYTEST_REQUIRE(Matrix4f({
        1, 0, 0, 1,
        0, 1, 0, 2,
        0, 0, 1, 3,
        0, 0, 0, 1
    }) == Matrix4f::translation(Vector4f::point(1, 2, 3)));
}

TINYTEST_TEST(matrix4, scale)
{
    TINYTEST_REQUIRE(Matrix4f({
        2, 0, 0, 0,
        0, 3, 0, 0,
        0, 0, 4, 0,
        0, 0, 0, 1
    }) == Matrix4f::scale(Vector4f::point(2, 3, 4)));
}

TINYTEST_TEST(matrix4, lookAt)
{
    TINYTEST_REQUIRE((Matrix4f::lookAt(Vector4f::point(5, 0, 0), Vector4f::point()) *
          Vector4f::point()).approxEqual(Vector4f::point(0, 0, -5)));

    TINYTEST_REQUIRE((Matrix4f::lookAt(Vector4f::point(0, 0, 5), Vector4f::point()) *
          Vector4f::point()).approxEqual(Vector4f::point(0, 0, -5)));

    Vector4f eye = Vector4f::point(1, -2, 3);
    TINYTEST_REQUIRE((Matrix4f::lookAt(eye, Vector4f()) * eye)
        .approxEqual(Vector4f::point()));
    
    Vector4f center = Vector4f::point(5, 3, 7);
    TINYTEST_REQUIRE((Matrix4f::lookAt(eye, center) * center)
        .approxEqual(Vector4f::point(0, 0, -eye.distance3(center))));
}

TINYTEST_TEST(matrix4, orthographic)
{
    float left   = 1;
    float right  = 2;
    float bottom = 3;
    float top    = 4;
    float near   = 5;
    float far    = 6;

    Matrix4f proj = Matrix4f::orthographic(left, right, bottom, top, near, far);

    TINYTEST_REQUIRE((proj * Vector4f::point(left, bottom, -near))
    .approxEqual(Vector4f::point(-1, -1, -1)));
    
    TINYTEST_REQUIRE((proj * Vector4f::point(left, bottom, -far))
        .approxEqual(Vector4f::point(-1, -1, 1)));
    
    TINYTEST_REQUIRE((proj * Vector4f::point(left, top, -near))
        .approxEqual(Vector4f::point(-1, 1, -1)));
    
    TINYTEST_REQUIRE((proj * Vector4f::point(left, top, -far))
        .approxEqual(Vector4f::point(-1, 1, 1)));
    
    TINYTEST_REQUIRE((proj * Vector4f::point(right, bottom, -near))
        .approxEqual(Vector4f::point(1, -1, -1)));
    
    TINYTEST_REQUIRE((proj * Vector4f::point(right, bottom, -far))
        .approxEqual(Vector4f::point(1, -1, 1)));
    
    TINYTEST_REQUIRE((proj * Vector4f::point(right, top, -near))
        .approxEqual(Vector4f::point(1, 1, -1)));
    
    TINYTEST_REQUIRE((proj * Vector4f::point(right, top, -far))
        .approxEqual(Vector4f::point(1, 1, 1)));
}

TINYTEST_TEST(matrix4, perspective)
{
    TINYTEST_REQUIRE(Matrix4f::perspective(radians(90.0f), 2, 1, 11)
        .approxEqual(Matrix4f::perspective(-2, 2, -1, 1, 1, 11)));
    
    float left   = -2;
    float right  = 2;
    float bottom = -1;
    float top    = 1;
    float near   = 1;
    float far    = 11;
    Matrix4f P = Matrix4f::perspective(left, right, bottom, top, near, far);
    TINYTEST_REQUIRE((P * Vector4f::point(left , bottom, -near))
        .approxEqual(Vector4f(-1, -1, -1, 1)));

    TINYTEST_REQUIRE((P * Vector4f::point(left , top   , -near))
        .approxEqual(Vector4f(-1,  1, -1, 1)));

    TINYTEST_REQUIRE((P * Vector4f::point(right, bottom, -near))
        .approxEqual(Vector4f( 1, -1, -1, 1)));

    TINYTEST_REQUIRE((P * Vector4f::point(right, top   , -near))
        .approxEqual(Vector4f( 1,  1, -1, 1)));
    
    TINYTEST_REQUIRE((P * Vector4f::point(0 , 0, -far))
        .approxEqual(Vector4f(0, 0, far, far)));
}

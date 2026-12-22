#ifndef TINYMATH_QUATERNION_TPP
#define TINYMATH_QUATERNION_TPP

#include "quaternion.hpp"
#include "common.hpp"
#include "vector4.hpp"
#include "matrix4.hpp"

#include <cmath>

template<typename T>
constexpr bool tinymath::Quaternion<T>::operator==(Quaternion const& rhs) const
{
    return w == rhs.w && x == rhs.x && y == rhs.y && z == rhs.z;
}

template<typename T>
constexpr bool tinymath::Quaternion<T>::approxEqual(Quaternion const& rhs, T eps) const
{
    return
        tinymath::approxEqual(w, rhs.w, eps) &&
        tinymath::approxEqual(x, rhs.x, eps) &&
        tinymath::approxEqual(y, rhs.y, eps) &&
        tinymath::approxEqual(z, rhs.z, eps);
}

template<typename T>
constexpr tinymath::Quaternion<T> tinymath::Quaternion<T>::operator-() const
{
    return Quaternion(-w, -x, -y, -z);
}

template<typename T>
constexpr tinymath::Quaternion<T> tinymath::Quaternion<T>::operator+(Quaternion const& rhs) const
{
    return Quaternion(w + rhs.w, x + rhs.x, y + rhs.y, z + rhs.z);
}

template<typename T>
constexpr tinymath::Quaternion<T>& tinymath::Quaternion<T>::operator+=(Quaternion const& rhs)
{
    w += rhs.w;
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
}

template<typename T>
constexpr tinymath::Quaternion<T> tinymath::Quaternion<T>::operator-(Quaternion const& rhs) const
{
    return Quaternion(w - rhs.w, x - rhs.x, y - rhs.y, z - rhs.z);
}

template<typename T>
constexpr tinymath::Quaternion<T>& tinymath::Quaternion<T>::operator-=(Quaternion const& rhs)
{
    w -= rhs.w;
    x -= rhs.x;
    y -= rhs.y;
    z -= rhs.z;
    return *this;
}

template<typename T>
constexpr tinymath::Quaternion<T> tinymath::Quaternion<T>::operator*(T scalar) const
{
    return Quaternion(scalar * w, scalar * x, scalar * y, scalar * z);
}

template<typename T>
constexpr tinymath::Quaternion<T>& tinymath::Quaternion<T>::operator*=(T scalar)
{
    w *= scalar;
    x *= scalar;
    y *= scalar;
    z *= scalar;
    return *this;
}

template<typename T>
constexpr tinymath::Quaternion<T> tinymath::Quaternion<T>::operator*(Quaternion const& rhs) const
{
    return Quaternion(
        (w * rhs.w) - (x * rhs.x) - (y * rhs.y) - (z * rhs.z),
        (w * rhs.x) + (x * rhs.w) + (y * rhs.z) - (z * rhs.y),
        (w * rhs.y) - (x * rhs.z) + (y * rhs.w) + (z * rhs.x),
        (w * rhs.z) + (x * rhs.y) - (y * rhs.x) + (z * rhs.w)
    );
}

template<typename T>
constexpr tinymath::Quaternion<T>& tinymath::Quaternion<T>::operator*=(Quaternion const& rhs)
{
    *this = *this * rhs;
    return *this;
}

template<typename T>
constexpr tinymath::Quaternion<T> tinymath::Quaternion<T>::operator/(T scalar) const
{
    return Quaternion(w / scalar, x / scalar, y / scalar, z / scalar);
}

template<typename T>
constexpr tinymath::Quaternion<T>& tinymath::Quaternion<T>::operator/=(T scalar)
{
    w /= scalar;
    x /= scalar;
    y /= scalar;
    z /= scalar;
    return *this;
}

template<typename T>
constexpr tinymath::Quaternion<T> tinymath::Quaternion<T>::conjugate() const
{
    return Quaternion(w, -x, -y, -z);
}

template<typename T>
T tinymath::Quaternion<T>::length() const
{
    return std::sqrt((w * w) + (x * x) + (y * y) + (z * z));
}

template<typename T>
tinymath::Quaternion<T>& tinymath::Quaternion<T>::normalize()
{
    T len = length();
    w /= len;
    x /= len;
    y /= len;
    z /= len;
    return *this;
}

template<typename T>
constexpr tinymath::Quaternion<T> tinymath::Quaternion<T>::inverse() const
{
    return conjugate() / ((w * w) + (x * x) + (y * y) + (z * z));
}
template<typename T>
constexpr tinymath::Vector4<T> tinymath::Quaternion<T>::rotate(tinymath::Vector4<T> const& point) const
{
    Quaternion u = operator*(Quaternion(point)) * conjugate();
    return tinymath::Vector4<T>(u.x, u.y, u.z, point.w);
}

template<typename T>
constexpr tinymath::Matrix4<T> tinymath::Quaternion<T>::matrix() const
{
    Matrix4<T> m;

    m[ 0] = ONE<T> - TWO<T> * ((y * y) + (z * z));
    m[ 1] = TWO<T> * ((x * y) - (w * z));
    m[ 2] = TWO<T> * ((x * z) + (w * y));

    m[ 4] = TWO<T> * ((x * y) + (w * z));
    m[ 5] = ONE<T> - TWO<T> * ((x * x) + (z * z));
    m[ 6] = TWO<T> * ((y * z) - (w * x));

    m[ 8] = TWO<T> * ((x * z) - (w * y));
    m[ 9] = TWO<T> * ((y * z) + (w * x));
    m[10] = ONE<T> - TWO<T> * ((x * x) + (y * y));

    m[15] = ONE<T>;

    return m;
}

template<typename T>
T tinymath::Quaternion<T>::angle() const
{
    return TWO<T> * std::atan2(imaginary().length3(), w);
}

template<typename T>
tinymath::Vector4<T> tinymath::Quaternion<T>::axis() const
{
    return imaginary().normalize3();
}

template<typename T>
tinymath::Quaternion<T> tinymath::Quaternion<T>::rotor(T angle, Vector4<T> axis)
{
    T halfAngle = angle / TWO<T>;
    return Quaternion(std::cos(halfAngle), std::sin(halfAngle) * axis);
}

#endif

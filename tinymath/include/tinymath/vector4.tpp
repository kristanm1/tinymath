#ifndef TINYMATH_VECTOR4_TPP
#define TINYMATH_VECTOR4_TPP

#include "vector4.hpp"
#include "common.hpp"

#include <cmath>
#include <cassert>

template<typename T>
constexpr T const& tinymath::Vector4<T>::operator[](int i) const
{
    switch (i)
    {
        case  0: return x;
        case  1: return y;
        case  2: return z;
        default:
            assert(false && "Vector::operator[] out of bounds");
        case  3:
            return w;
    }
}

template<typename T>
constexpr bool tinymath::Vector4<T>::operator==(Vector4 const& rhs) const
{
    return x == rhs.x && y == rhs.y && z == rhs.z && w == rhs.w;
}

template<typename T>
constexpr bool tinymath::Vector4<T>::approxEqual(Vector4 const& rhs, T eps) const
{
    return
        tinymath::approxEqual(x, rhs.x, eps) &&
        tinymath::approxEqual(y, rhs.y, eps) &&
        tinymath::approxEqual(z, rhs.z, eps) &&
        tinymath::approxEqual(w, rhs.w, eps);
}

template<typename T>
constexpr tinymath::Vector4<T> tinymath::Vector4<T>::operator-() const
{
    return Vector4(-x, -y, -z, -w);
}

template<typename T>
constexpr tinymath::Vector4<T> tinymath::Vector4<T>::operator+(Vector4 const& rhs) const
{
    return Vector4(x + rhs.x, y + rhs.y, z + rhs.z, w + rhs.w);
}

template<typename T>
constexpr tinymath::Vector4<T>& tinymath::Vector4<T>::operator+=(Vector4 const& rhs)
{
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    w += rhs.w;
    return *this;
}

template<typename T>
constexpr tinymath::Vector4<T> tinymath::Vector4<T>::operator-(Vector4 const& rhs) const
{
    return Vector4(x - rhs.x, y - rhs.y, z - rhs.z, w - rhs.w);
}

template<typename T>
constexpr tinymath::Vector4<T>& tinymath::Vector4<T>::operator-=(Vector4 const& rhs)
{
    x -= rhs.x;
    y -= rhs.y;
    z -= rhs.z;
    w -= rhs.w;
    return *this;
}

template<typename T>
constexpr tinymath::Vector4<T> tinymath::Vector4<T>::operator*(T rhs) const
{
    return Vector4(x * rhs, y * rhs, z * rhs, w * rhs );
}

template<typename T>
constexpr tinymath::Vector4<T>& tinymath::Vector4<T>::operator*=(T scalar)
{
    x *= scalar;
    y *= scalar;
    z *= scalar;
    w *= scalar;
    return *this;
}

template<typename T>
constexpr tinymath::Vector4<T> tinymath::Vector4<T>::operator/(T scalar) const
{
    return Vector4(x / scalar, y / scalar, z / scalar, w / scalar );
}

template<typename T>
constexpr tinymath::Vector4<T>& tinymath::Vector4<T>::operator/=(T scalar)
{
    x /= scalar;
    y /= scalar;
    z /= scalar;
    w /= scalar;
    return *this;
}

template<typename T>
constexpr T tinymath::Vector4<T>::dot3(Vector4 const& rhs) const
{
    return (x * rhs.x) + (y * rhs.y) + (z * rhs.z);
}

template<typename T>
constexpr T tinymath::Vector4<T>::dot4(Vector4 const& rhs) const
{
    return (x * rhs.x) + (y * rhs.y) + (z * rhs.z) + (w * rhs.w);
}

template<typename T>
constexpr tinymath::Vector4<T> tinymath::Vector4<T>::cross3(Vector4 const& rhs) const
{
    return Vector4::direction(
        (y * rhs.z) - (z * rhs.y),
        (z * rhs.x) - (x * rhs.z),
        (x * rhs.y) - (y * rhs.x)
    );
}

template<typename T>
T tinymath::Vector4<T>::length3() const
{
    return std::sqrt(dot3(*this));
}

template<typename T>
T tinymath::Vector4<T>::length4() const
{
    return std::sqrt(dot4(*this));
}

template<typename T>
T tinymath::Vector4<T>::distance3(Vector4 const& othr) const
{
    return operator-(othr).length3();
}

template<typename T>
T tinymath::Vector4<T>::distance4(Vector4 const& othr) const
{
    return operator-(othr).length4();
}

template<typename T>
tinymath::Vector4<T>& tinymath::Vector4<T>::normalize3()
{
    T len = length3();
    x /= len;
    y /= len;
    z /= len;
    return *this;
}

template<typename T>
tinymath::Vector4<T>& tinymath::Vector4<T>::normalize4()
{
    T len = length4();
    x /= len;
    y /= len;
    z /= len;
    w /= len;
    return *this;
}

#endif

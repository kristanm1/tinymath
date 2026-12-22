#ifndef TINYMATH_MATRIX4_TPP
#define TINYMATH_MATRIX4_TPP

#include "matrix4.hpp"
#include "common.hpp"
#include "vector4.hpp"
#include "quaternion.hpp"

#include <utility>

template<typename T>
constexpr tinymath::Matrix4<T>::Matrix4(std::array<T, 16> elems) : Matrix4()
{
    int i = 0;
    for (auto const& el : elems)
            data[i++] = el;
}

template<typename T>
constexpr bool tinymath::Matrix4<T>::operator==(Matrix4 const& rhs) const
{
    for (int i = 0; i < 16; i++)
        if (data[i] != rhs[i])
            return false;

    return true;
}

template<typename T>
constexpr bool tinymath::Matrix4<T>::approxEqual(Matrix4 const& rhs, T eps) const
{
    for (int i = 0; i < 16; i++)
        if (!tinymath::approxEqual(data[i], rhs[i], eps))
            return false;

    return true;
}

template<typename T>
constexpr tinymath::Matrix4<T> tinymath::Matrix4<T>::operator-() const
{
    Matrix4 A{};
    for (int i = 0; i < 16; i++)
        A[i] = -data[i];
    
    return A;
}

template<typename T>
constexpr tinymath::Matrix4<T> tinymath::Matrix4<T>::operator+(Matrix4 const& rhs) const
{
    Matrix4 A{};
    for (int i = 0; i < 16; i++)
        A[i] = data[i] + rhs[i];
    
    return A;
}

template<typename T>
constexpr tinymath::Matrix4<T>& tinymath::Matrix4<T>::operator+=(Matrix4 const& rhs)
{
    for (int i = 0; i < 16; i++)
        data[i] += rhs[i];
    
    return *this;
}

template<typename T>
constexpr tinymath::Matrix4<T> tinymath::Matrix4<T>::operator-(Matrix4 const& rhs) const
{
    Matrix4 A{};
    for (int i = 0; i < 16; i++)
        A[i] = data[i] - rhs.data[i];
    
    return A;
}

template<typename T>
constexpr tinymath::Matrix4<T>& tinymath::Matrix4<T>::operator-=(Matrix4 const& rhs)
{
    for (int i = 0; i < 16; i++)
        data[i] -= rhs.data[i];
    
    return *this;
}

template<typename T>
constexpr tinymath::Matrix4<T> tinymath::Matrix4<T>::operator*(Matrix4 const& rhs) const
{
    Matrix4 A{};
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 4; k++)
                A(i, j) += operator()(i, k) * rhs(k, j);

    return A;
}

template<typename T>
constexpr tinymath::Matrix4<T>& tinymath::Matrix4<T>::operator*=(Matrix4 const& rhs)
{
    *this = *this * rhs;
    return *this;
}

template<typename T>
constexpr tinymath::Vector4<T> tinymath::Matrix4<T>::operator*(tinymath::Vector4<T> const& vector) const
{
    Vector4<T> a{};
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            a[i] += operator()(i, j) * vector[j];
    
    return a;
}

template<typename T>
constexpr tinymath::Matrix4<T> tinymath::Matrix4<T>::operator*(T scalar) const
{
    Matrix4 A{};
    for (int i = 0; i < 16; i++)
        A[i] = scalar * data[i];
    
    return A;
}

template<typename T>
constexpr tinymath::Matrix4<T>& tinymath::Matrix4<T>::operator*=(T scalar)
{
    for (int i = 0; i < 16; i++)
        data[i] *= scalar;
    
    return *this;
}

template<typename T>
constexpr tinymath::Matrix4<T> tinymath::Matrix4<T>::operator/(T scalar) const
{
    Matrix4 A{};
    for (int i = 0; i < 16; i++)
        A[i] = data[i] / scalar;
    
    return A;
}

template<typename T>
constexpr tinymath::Matrix4<T>& tinymath::Matrix4<T>::operator/=(T scalar)
{
    for (int i = 0; i < 16; i++)
        data[i] /= scalar;
    
    return *this;
}

template<typename T>
constexpr tinymath::Matrix4<T>& tinymath::Matrix4<T>::transpose()
{
    for (int i = 0; i < 3; i++)
        for (int j = i + 1; j < 4; j++)
            std::swap(operator()(i, j), operator()(j, i));
    
    return *this;
}

template<typename T>
constexpr tinymath::Matrix4<T> tinymath::Matrix4<T>::identity()
{
    Matrix4 A;
    A[ 0] = T(1);
    A[ 5] = T(1);
    A[10] = T(1);
    A[15] = T(1);

    return A;
}

template<typename T>
constexpr tinymath::Matrix4<T> tinymath::Matrix4<T>::translation(tinymath::Vector4<T> const& translation)
{
    Matrix4 A = identity();
    A[ 3] = translation.x;
    A[ 7] = translation.y;
    A[11] = translation.z;

    return A;
}

template<typename T>
tinymath::Matrix4<T> tinymath::Matrix4<T>::rotation(T angle, Vector4<T> const& axis)
{
    return Quaternion<T>::rotor(angle, axis).matrix();
}

template<typename T>
constexpr tinymath::Matrix4<T> tinymath::Matrix4<T>::scale(tinymath::Vector4<T> const& scale)
{
    Matrix4 A{};
    A[ 0] = scale.x;
    A[ 5] = scale.y;
    A[10] = scale.z;
    A[15] = T(1);

    return A;
}

template<typename T>
tinymath::Matrix4<T> tinymath::Matrix4<T>::lookAt(
    tinymath::Vector4<T> const& eye,
    tinymath::Vector4<T> const& center,
    tinymath::Vector4<T> const& up
)
{
    Vector4<T> f = (center - eye).normalize3();
    Vector4<T> r = f.cross3(up).normalize3();
    Vector4<T> u = r.cross3(f);

    Matrix4 view{};
    view(0, 0) = r.x;
    view(0, 1) = r.y;
    view(0, 2) = r.z;
    view(1, 0) = u.x;
    view(1, 1) = u.y;
    view(1, 2) = u.z;
    view(2, 0) = -f.x;
    view(2, 1) = -f.y;
    view(2, 2) = -f.z;
    view(0, 3) = -r.dot3(eye);
    view(1, 3) = -u.dot3(eye);
    view(2, 3) =  f.dot3(eye);
    view(3, 3) = ONE<T>;

    return view;
}

template<typename T>
constexpr tinymath::Matrix4<T> tinymath::Matrix4<T>::orthographic(T left, T right, T bottom, T top, T zNear, T zFar)
{
    T width  = right - left;
    T height = top - bottom;
    T depth  = zFar - zNear;

    Matrix4 projection{};
    projection(0, 0) = TWO<T> / width;
    projection(0, 3) = -(left + right) / width;
    projection(1, 1) = TWO<T> / height;
    projection(1, 3) = -(bottom + top) / height;
    projection(2, 2) = -TWO<T> / depth;
    projection(2, 3) = -(zNear + zFar) / depth;
    projection(3, 3) = ONE<T>;

    return projection;
}

template<typename T>
constexpr tinymath::Matrix4<T> tinymath::Matrix4<T>::perspective(T left, T right, T bottom, T top, T zNear, T zFar)
{
    T width  = right - left;
    T height = top - bottom;
    T depth  = zFar - zNear;

    Matrix4 projection{};
    projection(0, 0) = TWO<T> * zNear / width;
    projection(0, 2) = (left + right) / width;
    projection(1, 1) = TWO<T> * zNear / height;
    projection(1, 2) = (bottom + top) / height;
    projection(2, 2) = -(zNear + zFar) / depth;
    projection(2, 3) = -(TWO<T> * zNear * zFar) / depth;
    projection(3, 2) = -ONE<T>;

    return projection;
}

template<typename T>
constexpr tinymath::Matrix4<T> tinymath::Matrix4<T>::perspective(T fovY, T aspectRatio, T zNear, T zFar)
{
    T top    = std::tan(fovY / TWO<T>) * zNear;
    T bottom = -top;
    T right  = top * aspectRatio;
    T left   = -right;

    return perspective(left, right, bottom, top, zNear, zFar);
}

#endif

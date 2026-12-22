#ifndef TINYMATH_VECTOR4_HPP
#define TINYMATH_VECTOR4_HPP

#include "common.hpp"

namespace tinymath
{

    template<typename T>
    struct Vector4
    {
        T x, y, z, w;

        [[nodiscard]]
        constexpr Vector4() : x{} , y{} , z{} , w{}  {}
        [[nodiscard]]
        constexpr Vector4(T x, T y, T z, T w) : x(x), y(y), z(z), w(w) {}

        [[nodiscard]]
        constexpr T const& operator[](int i) const;
        constexpr T&       operator[](int i)
        {
            return const_cast<T&>(static_cast<Vector4 const*>(this)->operator[](i));
        }

        [[nodiscard]]
        constexpr bool operator==(Vector4 const& rhs) const;
        [[nodiscard]]
        constexpr bool operator!=(Vector4 const& rhs) const { return !operator==(rhs); }

        [[nodiscard]]
        constexpr bool approxEqual(Vector4 const& rhs, T eps = static_cast<T>(1e-5)) const;

        [[nodiscard]]
        constexpr Vector4 operator-() const;

        [[nodiscard]]
        constexpr Vector4  operator+(Vector4 const& rhs) const;
        constexpr Vector4& operator+=(Vector4 const& rhs);

        [[nodiscard]]
        constexpr Vector4  operator-(Vector4 const& rhs) const;
        constexpr Vector4& operator-=(Vector4 const& rhs);

        [[nodiscard]]
        constexpr Vector4  operator*(T scalar) const;
        constexpr Vector4& operator*=(T scalar);
        [[nodiscard]]
        friend constexpr Vector4  operator*(T scalar, Vector4 const& rhs) { return rhs * scalar; }

        [[nodiscard]]
        constexpr Vector4  operator/(T scalar) const;
        constexpr Vector4& operator/=(T scalar);

        [[nodiscard]]
        constexpr T dot3(Vector4 const& rhs) const;
        [[nodiscard]]
        constexpr T dot4(Vector4 const& rhs) const;

        [[nodiscard]]
        constexpr Vector4 cross3(Vector4 const& rhs) const;

        [[nodiscard]]
        T length3() const;
        [[nodiscard]]
        T length4() const;

        [[nodiscard]]
        T distance3(Vector4 const& othr) const;
        [[nodiscard]]
        T distance4(Vector4 const& othr) const;

        Vector4& normalize3();
        Vector4& normalize4();

        [[nodiscard]]
        static constexpr Vector4 unitX() { return Vector4(ONE<T>, {}, {}, {}); }
        [[nodiscard]]
        static constexpr Vector4 unitY() { return Vector4({}, ONE<T>, {}, {}); }
        [[nodiscard]]
        static constexpr Vector4 unitZ() { return Vector4({}, {}, ONE<T>, {}); }
        [[nodiscard]]
        static constexpr Vector4 unitW() { return Vector4({}, {}, {}, ONE<T>); }

        [[nodiscard]]
        static constexpr Vector4 point(T x = {}, T y = {}, T z = {})     { return Vector4(x, y, z, ONE<T>); }
        [[nodiscard]]
        static constexpr Vector4 direction(T x = {}, T y = {}, T z = {}) { return Vector4(x, y, z, {}); }
    };

}

#include "vector4.tpp"

#endif

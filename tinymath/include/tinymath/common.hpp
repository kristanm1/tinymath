#ifndef TINYMATH_COMMON_HPP
#define TINYMATH_COMMON_HPP

#include <cmath>
#include <type_traits>

namespace tinymath
{

    template<typename T>
    constexpr T ONE = static_cast<T>(1);

    template<typename T>
    constexpr T TWO = static_cast<T>(2);

    template<typename T>
    constexpr T PI  = static_cast<T>(3.14159265358979323846);

    template<typename T>
    [[nodiscard]]
    constexpr T radians(T degrees)
    {
        static_assert(std::is_floating_point_v<T>);
        return PI<T> * degrees / static_cast<T>(180);
    }

    template<typename T>
    [[nodiscard]]
    constexpr T degrees(T radians)
    {
        static_assert(std::is_floating_point_v<T>);
        return static_cast<T>(180) * radians / PI<T>;
    }

    template<typename T>
    [[nodiscard]]
    constexpr bool approxEqual(T a, T b, T eps = static_cast<T>(1e-5))
    {
        static_assert(std::is_floating_point_v<T>);
        return std::abs(a - b) < eps;
    }

}

#endif

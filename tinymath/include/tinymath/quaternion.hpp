#ifndef TINYMATH_QUATERNION_HPP
#define TINYMATH_QUATERNION_HPP

namespace tinymath
{

    template<typename T>
    struct Vector4;

    template<typename T>
    struct Matrix4;

    template<typename T>
    struct Quaternion
    {
        T w, x, y, z;

        [[nodiscard]]
        constexpr Quaternion() : w{} , x{} , y{} , z{}  {}
        [[nodiscard]]
        constexpr Quaternion(T w, T x, T y, T z) : w(w), x(x), y(y), z(z) {}
        [[nodiscard]]
        constexpr explicit Quaternion(Vector4<T> imaginary)
            : Quaternion({}, imaginary.x, imaginary.y, imaginary.z) {}
        [[nodiscard]]
        constexpr explicit Quaternion(T w, Vector4<T> imaginary)
            : Quaternion(w , imaginary.x, imaginary.y, imaginary.z) {}

        [[nodiscard]]
        constexpr Vector4<T> imaginary() const { return Vector4<T>::direction(x, y, z); }

        [[nodiscard]]
        constexpr bool operator==(Quaternion const& rhs) const;
        [[nodiscard]]
        constexpr bool operator!=(Quaternion const& rhs) const { return !operator==(rhs); }

        [[nodiscard]]
        constexpr bool approxEqual(Quaternion const& rhs, T eps = static_cast<T>(1e-5)) const;

        [[nodiscard]]
        constexpr Quaternion operator-() const;

        [[nodiscard]]
        constexpr Quaternion  operator+(Quaternion const& rhs) const;
        constexpr Quaternion& operator+=(Quaternion const& rhs);

        [[nodiscard]]
        constexpr Quaternion  operator-(Quaternion const& rhs) const;
        constexpr Quaternion& operator-=(Quaternion const& rhs);

        [[nodiscard]]
        constexpr Quaternion  operator*(T scalar) const;
        constexpr Quaternion& operator*=(T scalar);
        friend constexpr Quaternion operator*(T scalar, Quaternion const& rhs) { return rhs * scalar; }

        [[nodiscard]]
        constexpr Quaternion  operator*(Quaternion const& rhs) const;
        constexpr Quaternion& operator*=(Quaternion const& rhs);

        [[nodiscard]]
        constexpr Quaternion  operator/(T scalar) const;
        constexpr Quaternion& operator/=(T scalar);

        [[nodiscard]]
        T           length() const;
        Quaternion& normalize();

        [[nodiscard]]
        constexpr Quaternion conjugate() const;
        [[nodiscard]]
        constexpr Quaternion inverse() const;

        /**
         * @pre The quaternion must be normalized (unit length)
         */
        [[nodiscard]]
        constexpr Vector4<T> rotate(Vector4<T> const& point) const;

        /**
         * @brief Create rotation matrix from quaternion
         * @pre The quaternion must be normalized (unit length)
         */
        [[nodiscard]]
        constexpr Matrix4<T> matrix() const;
        
        /**
         * @brief Return rotation angle in radians from range [0, 2*PI]
         * @pre The quaternion must be normalized (unit length)
         */
        [[nodiscard]]
        T angle() const;

        /**
         * @brief Returns normalized rotation axis
         * @pre Quaternion's imaginary part must have nonzero length
         */
        [[nodiscard]]
        Vector4<T> axis() const; 

        /**
         * @brief Create a rotation quaternion from an angle and axis.
         * @pre Angle is in radians
         * @pre Axis must be normalized (unit length)
         */
        [[nodiscard]]
        static Quaternion rotor(T angle, Vector4<T> axis);

        [[nodiscard]]
        constexpr static Quaternion scalar(T w = {}) { return Quaternion(w, {}, {}, {}); }
        [[nodiscard]]
        constexpr static Quaternion pure(T x = {}, T y = {}, T z = {}) { return Quaternion({}, x, y, z);}

    };

}

#include "quaternion.tpp"

#endif

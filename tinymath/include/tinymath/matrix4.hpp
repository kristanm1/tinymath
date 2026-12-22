#ifndef TINYMATH_MATRIX4_HPP
#define TINYMATH_MATRIX4_HPP

#include <array>

namespace tinymath
{

    template<typename T>
    struct Vector4;
    
    template<typename T>
    struct Matrix4
    {
        T data[16];
        
        [[nodiscard]]
        constexpr Matrix4() : data{} {}
        [[nodiscard]]
        constexpr Matrix4(std::array<T, 16> elems);

        [[nodiscard]]
        constexpr T const& operator[](int i) const { return data[i]; }
        constexpr T&       operator[](int i)
        {
            return const_cast<T&>(static_cast<Matrix4 const*>(this)->operator[](i));
        }

        [[nodiscard]]
        constexpr T const& operator()(int i, int j) const { return data[(4 * i) + j]; }
        constexpr T&       operator()(int i, int j)       { return data[(4 * i) + j]; }

        [[nodiscard]]
        constexpr bool operator==(Matrix4 const& rhs) const;
        [[nodiscard]]
        constexpr bool operator!=(Matrix4 const& rhs) const { return !operator==(rhs); }

        [[nodiscard]]
        constexpr bool approxEqual(Matrix4 const& rhs, T eps = static_cast<T>(1e-5)) const;

        [[nodiscard]]
        constexpr Matrix4 operator-() const;

        [[nodiscard]]
        constexpr Matrix4  operator+(Matrix4 const& rhs) const;
        constexpr Matrix4& operator+=(Matrix4 const& rhs);

        [[nodiscard]]
        constexpr Matrix4  operator-(Matrix4 const& rhs) const;
        constexpr Matrix4& operator-=(Matrix4 const& rhs);

        [[nodiscard]]
        constexpr Matrix4  operator*(Matrix4 const& rhs) const;
        constexpr Matrix4& operator*=(Matrix4 const& rhs);

        [[nodiscard]]
        constexpr Vector4<T>  operator*(Vector4<T> const& vector) const;
        friend constexpr Vector4<T> operator*(Vector4<T> const& vector, Matrix4 const& rhs)
        {
            Vector4<T> a;
            for (int i = 0; i < 4; i++)
                for (int j = 0; j < 4; j++)
                    a[i] += vector[j] * rhs(j, i);

            return a;
        }

        friend constexpr Vector4<T>& operator*=(Vector4<T>& vector, Matrix4 const& rhs)
        {
            vector = vector * rhs;
            return vector;
        }

        [[nodiscard]]
        constexpr Matrix4  operator*(T scalar) const;
        constexpr Matrix4& operator*=(T scalar);
        [[nodiscard]]
        constexpr friend Matrix4 operator*(T scalar, Matrix4 const& rhs) { return rhs * scalar; }

        [[nodiscard]]
        constexpr Matrix4  operator/(T scalar) const;
        constexpr Matrix4& operator/=(T scalar);

        constexpr Matrix4& transpose();

        [[nodiscard]]
        static constexpr Matrix4 identity();

        [[nodiscard]]
        static constexpr Matrix4 translation(Vector4<T> const& translation);
        [[nodiscard]]
        static constexpr Matrix4 scale(Vector4<T> const& scale);

        /**
         * @brief Create a rotation matrix from an angle and axis.
         * @pre Angle is in radians
         * @pre Axis must be normalized (unit length)
         */
        [[nodiscard]]
        static Matrix4 rotation(T angle, Vector4<T> const& axis);

        /**
         * @pre Viewing direction and up vector must not be parallel
         * @pre Eye position and target position must be different
         */
        [[nodiscard]]
        static Matrix4 lookAt(
            Vector4<T> const& eye, Vector4<T> const& center, Vector4<T> const& up = Vector4<T>::unitY());

        [[nodiscard]]
        static constexpr Matrix4 orthographic(T left, T right, T bottom, T top, T zNear, T zFar);

        [[nodiscard]]
        static constexpr Matrix4 perspective(T left, T right, T bottom, T top, T zNear, T zFar);
        [[nodiscard]]
        static constexpr Matrix4 perspective(T fovY, T aspectRatio, T zNear, T zFar);

    };

}

#include "matrix4.tpp"

#endif

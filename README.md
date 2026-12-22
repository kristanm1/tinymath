# tinymath

![CI](https://github.com/kristanm1/tinymath/actions/workflows/ci.yml/badge.svg)
![License](https://img.shields.io/github/license/kristanm1/tinymath)
![CMake](https://img.shields.io/badge/CMake-supported-brightgreen)
![C++17](https://img.shields.io/badge/C%2B%2B-17-blue.svg)

A small header-only C++17 math library for 3D graphics: 4D vectors, 4×4 matrices and quaternions.

## Features

- `Vector4<T>`: arithmetic, dot and cross products, length, distance, normalization
- `Matrix4<T>`: arithmetic, transpose, translation, scale, rotation, look-at, orthographic and perspective projection
- `Quaternion<T>`: Hamilton product, conjugate, inverse, rotation, conversion to matrix
- Helpers: `radians`, `degrees`, `approxEqual`, `PI<T>`

## Conventions

| Topic | Convention |
|---|---|
| Vectors | `M * v` treats `v` as a column vector, `v * M` as a row vector |
| Angles | Radians |
| Handedness | Right-handed, camera looks down -Z |
| Clip space | OpenGL style, depth in [-1, 1] after perspective divide |
| Quaternion order | `(w, x, y, z)` |

The data is row-major, so pass `GL_TRUE` for `transpose` when uploading a matrix with `glUniformMatrix4fv`.

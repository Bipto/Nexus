#pragma once

#include <concepts>

#include <Maths/Numeric.hpp>

namespace Nexus::Maths
{
    template <Numeric T>
    struct Vector2
    {
        union {
            struct
            {
                T X, Y;
            };
            struct
            {
                T R, G;
            };
        };

        Vector2() = default;
        Vector2(T value);
        Vector2(T x, T y);

        static Vector2<T> Add(Vector2<T> a, Vector2<T> b);
        static Vector2<T> Subtract(Vector2<T> a, Vector2<T> b);
        static Vector2<T> Multiply(Vector2<T> a, Vector2<T> b);
        static Vector2<T> Divide(Vector2<T> a, Vector2<T> b);
        static Vector2<T> Modulus(Vector2<T> a, Vector2<T> b);
        static Vector2<T> Negate(Vector2<T> a);
        static bool Equals(Vector2<T> a, Vector2<T> b);

        // utility functions
        static Vector2<T> Zero();
        static Vector2<T> One();
        static Vector2<T> UnitX();
        static Vector2<T> UnitY();

        static Vector2<T> Barycentric(Vector2<T> value1, Vector2<T> value2, Vector2<T> value3, T amount1, T amount2)
            requires std::floating_point<T>;

        static Vector2<T> CatmullRom(Vector2<T> value1, Vector2<T> value2, Vector2<T> value3, Vector2<T> value4,
                                     T amount)
            requires std::floating_point<T>;
    };
} // namespace Nexus::Maths

#include <Maths/Vector2.inl>
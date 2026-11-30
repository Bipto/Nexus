#pragma once

#include <concepts>

#include <Maths/Helpers.hpp>
#include <Maths/Numeric.hpp>
#include <Maths/Vector2.hpp>

namespace Nexus::Maths
{
    template <Numeric T>
    Vector2<T>::Vector2(T value) : X{value}, Y{value}
    {
    }

    template <Numeric T>
    Vector2<T>::Vector2(T x, T y) : X{x}, Y{y}
    {
    }

    template <Numeric T>
    Vector2<T> Vector2<T>::Add(Vector2<T> a, Vector2<T> b)
    {
        return Vector2<T>(a.X + b.X, a.Y + b.Y);
    }

    template <Numeric T>
    Vector2<T> Vector2<T>::Subtract(Vector2<T> a, Vector2<T> b)
    {
        return Vector2<T>(a.X - b.X, a.Y - b.Y);
    }

    template <Numeric T>
    Vector2<T> Vector2<T>::Multiply(Vector2<T> a, Vector2<T> b)
    {
        return Vector2<T>(a.X * b.X, a.Y * b.Y);
    }

    template <Numeric T>
    Vector2<T> Vector2<T>::Divide(Vector2<T> a, Vector2<T> b)
    {
        return Vector2<T>(a.X / b.X, a.Y / b.Y);
    }

    template <Numeric T>
    Vector2<T> Vector2<T>::Modulus(Vector2<T> a, Vector2<T> b)
    {
        return Vector2<T>(a.X % b.X, a.Y % b.Y);
    }

    template <Numeric T>
    Vector2<T> Vector2<T>::Negate(Vector2<T> v)
    {
        return Vector2<T>(-v.X, -v.Y);
    }

    template <Numeric T>
    bool Vector2<T>::Equals(Vector2<T> a, Vector2<T> b)
    {
        return a.X == b.X && a.Y == b.Y;
    }

    template <Numeric T>
    static Vector2<T> Vector2<T>::Zero()
    {
        return Vector2<T>(0, 0);
    }

    template <Numeric T>
    static Vector2<T> Vector2<T>::One()
    {
        return Vector2<T>(1, 1);
    }

    template <Numeric T>
    static Vector2<T> Vector2<T>::UnitX()
    {
        return Vector2<T>(1, 0);
    }

    template <Numeric T>
    static Vector2<T> Vector2<T>::UnitY()
    {
        return Vector2<T>(0, 1);
    }

    template <Numeric T>
    static Vector2<T> Barycentric(Vector2<T> value1, Vector2<T> value2, Vector2<T> value3, T amount1, T amount2)
        requires std::floating_point<T>
    {
        return Vector2<T>(Barycentric(value1.X, value2.X, value3.X, amount1, amount2),
                          Barycentric(value1.Y, value2.Y, value3.Y, amount1, amount2));
    }

    template <Numeric T>
    static Vector2<T> CatmullRom(Vector2<T> value1, Vector2<T> value2, Vector2<T> value3, Vector2<T> value4, T amount)
        requires std::floating_point<T>
    {
        return Vector2<T>(CatmullRom(value1.X, value2.X, value3.X, value4.X, amount),
                          CatmullRom(value1.X, value2.X, value3.X, value4.X, amount));
    }
} // namespace Nexus::Maths
#pragma once

#include <concepts>

#include <Maths/Helpers.hpp>
#include <Maths/Numeric.hpp>

namespace Nexus::Maths
{
    template <Numeric T>
    static float Barycentric(T value1, T value2, T value3, T amount1, T amount2)
    {
        // implemented using
        // https://github.com/MonoGame/MonoGame/blob/c425fad233be6783470e38721984b61012152544/MonoGame.Framework/MathHelper.cs#L64
        // as a reference
        return value1 + (value2 - value1) * amount1 + (value3 - value1) * amount2;
    }

    template <std::convertible_to<float> T>
    static float CatmullRom(T value1, T value2, T value3, T value4, T amount)
    {
        // implemented using
        // https://github.com/MonoGame/MonoGame/blob/c425fad233be6783470e38721984b61012152544/MonoGame.Framework/MathHelper.cs#L78
        // as a reference

        T amountSquared = amount * amount;
        T amountCubed = amountSquared * amount;

        return (0.5 * (2.0 * value2 + (value3 - value1) * amount +
                       (2.0 * value1 - 5.0 * value2 + 4.0 * value3 - value4) * amountSquared +
                       (3.0 * value2 - value1 - 3.0 * value3 + value4) * amountCubed));
    }
} // namespace Nexus::Maths
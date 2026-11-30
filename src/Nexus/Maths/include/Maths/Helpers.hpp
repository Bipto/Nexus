#pragma once

#include <concepts>

#include <Maths/Numeric.hpp>

namespace Nexus::Maths
{
    template <Numeric T>
    static float Barycentric(T value1, T value2, T value3, T amount1, T amount2);

    template <std::convertible_to<float> T>
    static float CatmullRom(T value1, T value2, T value3, T value4, T amount);
} // namespace Nexus::Maths

#include <Maths/Helpers.inl>
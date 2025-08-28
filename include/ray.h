#pragma once

#include "vec3.h"

/// @struct Ray
/// @brief Parametric ray: origin + t * direction.
struct Ray {
    Vec3 origin;
    Vec3 direction;

    Ray() noexcept = default;
    /// @brief Construct ray.
    /// @param o Origin.
    /// @param d Direction.
    Ray(const Vec3& o, const Vec3& d) noexcept : origin(o), direction(d) {}

    /// @brief Point at parameter t.
    /// @param t Parameter.
    /// @return Point.
    [[nodiscard]] Vec3 at(double t) const noexcept { return origin + t * direction; }
};
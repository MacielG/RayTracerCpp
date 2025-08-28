#pragma once

#include "vec3.h"
#include <memory>

/// @class Texture
/// @brief Abstract base for textures.
class Texture {
public:
    virtual ~Texture() = default;

    /// @brief Get color at point.
    /// @param u U coord.
    /// @param v V coord.
    /// @param p Point.
    /// @return Color.
    virtual Vec3 value(double u, double v, const Vec3& p) const noexcept = 0;
};
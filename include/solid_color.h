#pragma once

#include "texture.h"

/// @class SolidColor
/// @brief Constant color texture.
class SolidColor : public Texture {
public:
    SolidColor() = default;
    /// @brief Construct with color.
    /// @param c Color.
    SolidColor(const Vec3& c) : color_value(c) {}
    SolidColor(double r, double g, double b) : color_value(r, g, b) {}

    /// @brief Get color (constant).
    Vec3 value(double, double, const Vec3&) const noexcept override { return color_value; }

private:
    Vec3 color_value{0.0, 0.0, 0.0};
};
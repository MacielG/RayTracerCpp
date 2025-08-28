#pragma once

#include "texture.h"
#include <cmath>

/// @class CheckerTexture
/// @brief Procedural checker pattern texture.
class CheckerTexture : public Texture {
public:
    CheckerTexture() = default;
    /// @brief Construct with even/odd textures.
    /// @param t0 Even texture.
    /// @param t1 Odd texture.
    CheckerTexture(std::shared_ptr<Texture> t0, std::shared_ptr<Texture> t1) : even(t0), odd(t1) {}

    /// @brief Get color at (u,v,p).
    /// @param u U coord.
    /// @param v V coord.
    /// @param p Point.
    /// @return Color.
    Vec3 value(double u, double v, const Vec3& p) const noexcept override {
        auto sines = std::sin(10*p.x) * std::sin(10*p.y) * std::sin(10*p.z);
        return sines < 0 ? odd->value(u,v,p) : even->value(u,v,p);
    }

private:
    std::shared_ptr<Texture> even;
    std::shared_ptr<Texture> odd;
};
#pragma once

#include "material.h"
#include "texture.h"
#include <memory>

/// @class DiffuseLight
/// @brief Emissive material for light sources.
class DiffuseLight : public Material {
public:
    /// @brief Construct with emit texture.
    /// @param a Emit texture.
    DiffuseLight(std::shared_ptr<Texture> a) : emit(a) {}

    /// @brief Scatter (lights don't scatter).
    /// @return False.
    bool scatter(const Ray&, const HitRecord&, Vec3&, Ray&) const noexcept override { return false; }

    /// @brief Emitted color.
    /// @param u U.
    /// @param v V.
    /// @param p Point.
    /// @return Emitted color.
    Vec3 emitted(double u, double v, const Vec3& p) const noexcept override { return emit->value(u, v, p); }

private:
    std::shared_ptr<Texture> emit;
};
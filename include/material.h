#pragma once

#include "ray.h"
#include "hit_record.h"
#include "vec3.h"

/// @class Material
/// @brief Abstract base for materials.
class Material {
public:
    virtual ~Material() = default;

    /// @brief Scatter incident ray.
    /// @param r_in Incident ray.
    /// @param rec Hit record.
    /// @param attenuation Attenuation.
    /// @param scattered Scattered ray.
    /// @return True if scattered.
    virtual bool scatter(const Ray& r_in, const HitRecord& rec, Vec3& attenuation, Ray& scattered) const noexcept = 0;

    /// @brief Emitted light.
    /// @param u U.
    /// @param v V.
    /// @param p Point.
    /// @return Emitted color.
    virtual Vec3 emitted(double u, double v, const Vec3& p) const noexcept { return Vec3(0,0,0); }
};
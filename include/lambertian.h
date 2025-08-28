#pragma once

#include "material.h"
#include "texture.h"
#include "random_util.h"
#include "solid_color.h"

/// @class Lambertian
/// @brief Diffuse material.
class Lambertian : public Material {
public:
    /// @brief Construct with albedo texture.
    /// @param a Albedo.
    explicit Lambertian(std::shared_ptr<Texture> a) : albedo(a) {}
    explicit Lambertian(const Vec3& a) : albedo(std::make_shared<SolidColor>(a)) {}

    /// @brief Scatter ray diffusely.
    bool scatter(const Ray& r_in, const HitRecord& rec, Vec3& attenuation, Ray& scattered) const noexcept override {
        auto scatter_direction = rec.normal + random_unit_vector();
        if (scatter_direction.near_zero()) scatter_direction = rec.normal;

        scattered = Ray(rec.p, scatter_direction);
        attenuation = albedo->value(rec.u, rec.v, rec.p);
        return true;
    }

private:
    std::shared_ptr<Texture> albedo;
};
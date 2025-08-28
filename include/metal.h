#pragma once

#include "material.h"
#include "texture.h"
#include "random_util.h"
#include "solid_color.h"

/// @class Metal
/// @brief Reflective material with fuzz.
class Metal : public Material {
public:
    /// @brief Construct with albedo and fuzz.
    /// @param a Albedo.
    /// @param f Fuzz (0-1).
    Metal(std::shared_ptr<Texture> a, double f) : albedo(a), fuzz(f < 1 ? f : 1) {}
    Metal(const Vec3& a, double f) : albedo(std::make_shared<SolidColor>(a)), fuzz(f < 1 ? f : 1) {}

    /// @brief Scatter ray reflectively.
    bool scatter(const Ray& r_in, const HitRecord& rec, Vec3& attenuation, Ray& scattered) const noexcept override {
        Vec3 reflected = reflect(unit_vector(r_in.direction), rec.normal);
        scattered = Ray(rec.p, reflected + fuzz * random_in_unit_sphere());
        attenuation = albedo->value(rec.u, rec.v, rec.p);
        return dot(scattered.direction, rec.normal) > 0;
    }

private:
    std::shared_ptr<Texture> albedo;
    double fuzz;
};
#pragma once

#include "material.h"
#include "random_util.h"
#include <cmath>

/// @class Dielectric
/// @brief Transparent refractive material (e.g., glass).
class Dielectric : public Material {
public:
    /// @brief Construct with refraction index.
    /// @param ri Refraction index.
    explicit Dielectric(double ri) noexcept : ref_idx(ri) {}

    /// @brief Scatter ray (refract/reflect).
    /// @param r_in Incident ray.
    /// @param rec Hit record.
    /// @param attenuation Attenuation color.
    /// @param scattered Scattered ray.
    /// @return True if scattered.
    bool scatter(const Ray& r_in, const HitRecord& rec, Vec3& attenuation, Ray& scattered) const noexcept override {
        attenuation = Vec3(1.0, 1.0, 1.0);
        double etai_over_etat = rec.front_face ? (1.0 / ref_idx) : ref_idx;

        Vec3 unit_direction = unit_vector(r_in.direction);
        double cos_theta = std::fmin(dot(-unit_direction, rec.normal), 1.0);
        double sin_theta = std::sqrt(1.0 - cos_theta * cos_theta);

        bool cannot_refract = etai_over_etat * sin_theta > 1.0;
        Vec3 direction;
        if (cannot_refract || reflectance(cos_theta, etai_over_etat) > random_double()) {
            direction = reflect(unit_direction, rec.normal);
        } else {
            direction = refract(unit_direction, rec.normal, etai_over_etat);
        }

        scattered = Ray(rec.p, direction);
        return true;
    }

private:
    double ref_idx{1.5};

    static double reflectance(double cosine, double ref_idx) noexcept {
        auto r0 = (1 - ref_idx) / (1 + ref_idx);
        r0 = r0 * r0;
        return r0 + (1 - r0) * std::pow((1 - cosine), 5);
    }
};
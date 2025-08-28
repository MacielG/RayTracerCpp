#pragma once

#include "hittable.h"
#include "material.h"
#include <memory>
#include <cmath>

/// @class Sphere
/// @brief Spherical hittable with material.
class Sphere : public Hittable {
public:
    Sphere() = default;
    /// @brief Construct sphere.
    /// @param cen Center.
    /// @param r Radius.
    /// @param m Material.
    Sphere(Vec3 cen, double r, std::shared_ptr<Material> m) : center(cen), radius(r), mat_ptr(std::move(m)) {}

    /// @brief Ray intersection.
    bool hit(const Ray& r, double t_min, double t_max, HitRecord& rec) const noexcept override {
        Vec3 oc = r.origin - center;
        auto a = r.direction.length_squared();
        auto half_b = dot(oc, r.direction);
        auto c = oc.length_squared() - radius * radius;

        auto discriminant = half_b * half_b - a * c;
        if (discriminant < 0) return false;
        auto sqrtd = std::sqrt(discriminant);

        auto root = (-half_b - sqrtd) / a;
        if (root <= t_min || t_max <= root) {
            root = (-half_b + sqrtd) / a;
            if (root <= t_min || t_max <= root) return false;
        }

        rec.t = root;
        rec.p = r.at(rec.t);
        Vec3 outward_normal = (rec.p - center) / radius;
        rec.set_face_normal(r, outward_normal);
        get_sphere_uv(outward_normal, rec.u, rec.v);
        rec.mat_ptr = mat_ptr;
        return true;
    }

    /// @brief Bounding box.
    bool bounding_box(AABB& output_box) const noexcept override {
        output_box = AABB(center - Vec3(radius, radius, radius), center + Vec3(radius, radius, radius));
        return true;
    }

private:
    Vec3 center;
    double radius = 1.0;
    std::shared_ptr<Material> mat_ptr;

    static void get_sphere_uv(const Vec3& p, double& u, double& v) noexcept {
        constexpr double PI = 3.14159265358979323846;
        auto theta = std::acos(-p.y);
        auto phi = std::atan2(-p.z, p.x) + PI;
        u = phi / (2 * PI);
        v = theta / PI;
    }
};
#pragma once

#include "vec3.h"
#include <memory>

class Material; // forward

/// @struct HitRecord
/// @brief Stores hit information from ray intersection.
struct HitRecord {
    Vec3 p;            ///< Hit point.
    Vec3 normal;       ///< Surface normal.
    std::shared_ptr<Material> mat_ptr; ///< Material at hit.
    double t{};        ///< Ray parameter t.
    double u{}, v{};   ///< Texture coordinates.
    bool front_face{}; ///< True if ray hit front face.

    /// @brief Set normal based on ray direction.
    /// @param r Ray.
    /// @param outward_normal Outward normal.
    inline void set_face_normal(const Ray& r, const Vec3& outward_normal) noexcept {
        front_face = dot(r.direction, outward_normal) < 0;
        normal = front_face ? outward_normal : -outward_normal;
    }
};
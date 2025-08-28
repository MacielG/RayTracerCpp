#pragma once

#include "ray.h"
#include "hit_record.h"
#include "aabb.h"

/// @class Hittable
/// @brief Abstract base for ray-intersectable objects.
struct Hittable {
    virtual ~Hittable() = default;

    /// @brief Check ray intersection.
    /// @param r Ray.
    /// @param t_min Min t.
    /// @param t_max Max t.
    /// @param rec Hit record.
    /// @return True if hit.
    virtual bool hit(const Ray& r, double t_min, double t_max, HitRecord& rec) const noexcept = 0;

    /// @brief Get bounding box.
    /// @param output_box Output AABB.
    /// @return True if has box.
    virtual bool bounding_box(AABB& output_box) const noexcept = 0;
};
#pragma once

#include "vec3.h"
#include "ray.h"

/// @class AABB
/// @brief Axis-aligned bounding box for acceleration structures.
/// Supports ray intersection tests and merging of boxes.
class AABB {
public:
    AABB() = default;
    /// @brief Construct AABB from min/max points.
    /// @param a Minimum coordinates.
    /// @param b Maximum coordinates.
    AABB(const Vec3& a, const Vec3& b) : minimum(a), maximum(b) {}

    /// @brief Get minimum coordinates.
    Vec3 min() const noexcept { return minimum; }
    /// @brief Get maximum coordinates.
    Vec3 max() const noexcept { return maximum; }

    /// @brief Check if ray intersects the AABB within t range.
    /// @param r The ray.
    /// @param t_min Min t value.
    /// @param t_max Max t value.
    /// @return True if intersects.
    bool hit(const Ray& r, double t_min, double t_max) const noexcept {
        for (int a = 0; a < 3; ++a) {
            auto invD = 1.0 / r.direction[a];
            auto t0 = (minimum[a] - r.origin[a]) * invD;
            auto t1 = (maximum[a] - r.origin[a]) * invD;
            if (invD < 0.0) std::swap(t0, t1);
            t_min = t0 > t_min ? t0 : t_min;
            t_max = t1 < t_max ? t1 : t_max;
            if (t_max <= t_min) return false;
        }
        return true;
    }

    /// @brief Merge two AABBs into a surrounding box.
    /// @param box0 First box.
    /// @param box1 Second box.
    /// @return Surrounding AABB.
    static AABB surrounding_box(const AABB& box0, const AABB& box1) noexcept {
        Vec3 small(std::fmin(box0.min().x, box1.min().x),
                   std::fmin(box0.min().y, box1.min().y),
                   std::fmin(box0.min().z, box1.min().z));
        Vec3 big(std::fmax(box0.max().x, box1.max().x),
                 std::fmax(box0.max().y, box1.max().y),
                 std::fmax(box0.max().z, box1.max().z));
        return AABB(small, big);
    }

private:
    Vec3 minimum{0,0,0};
    Vec3 maximum{0,0,0};
};
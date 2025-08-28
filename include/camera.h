#pragma once

#include "vec3.h"
#include "ray.h"
#include "random_util.h"
#include <cmath>

/// @class Camera
/// @brief Defines camera for generating rays.
/// Supports defocus blur (lens radius).
class Camera {
public:
    Camera(Vec3 lookfrom, Vec3 lookat, Vec3 vup, double vfov, double aspect_ratio, double aperture, double focus_dist) {
    constexpr double PI = 3.14159265358979323846;
    auto theta = vfov * PI / 180.0;
        auto h = std::tan(theta / 2.0);
        viewport_height = 2.0 * h;
        viewport_width = aspect_ratio * viewport_height;

        w = unit_vector(lookfrom - lookat);
        u = unit_vector(cross(vup, w));
        v = cross(w, u);

        origin = lookfrom;
        horizontal = focus_dist * viewport_width * u;
        vertical = focus_dist * viewport_height * v;
        lower_left_corner = origin - horizontal/2 - vertical/2 - focus_dist*w;

        lens_radius = aperture / 2.0;
    }

    /// @brief Generate ray through pixel (s,t) with random offset for defocus.
    /// @param s Horizontal offset.
    /// @param t Vertical offset.
    /// @return Ray.
    Ray get_ray(double s, double t) const noexcept {
        Vec3 rd = lens_radius * random_in_unit_disk();
        Vec3 offset = u * rd.x + v * rd.y;
        return Ray(origin + offset, lower_left_corner + s*horizontal + t*vertical - origin - offset);
    }

private:
    Vec3 origin;
    Vec3 lower_left_corner;
    Vec3 horizontal;
    Vec3 vertical;
    Vec3 u, v, w;
    double lens_radius;
    double viewport_height;
    double viewport_width;

    static Vec3 random_in_unit_disk() {
        while (true) {
            auto p = Vec3(random_double(-1,1), random_double(-1,1), 0);
            if (p.length_squared() < 1) return p;
        }
    }
};
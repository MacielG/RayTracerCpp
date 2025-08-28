#pragma once

#include <random>
#include "vec3.h"

/// @brief Random double [0,1).
inline double random_double() {
    thread_local std::mt19937_64 gen(std::random_device{}());
    thread_local std::uniform_real_distribution<double> dist(0.0, 1.0);
    return dist(gen);
}

/// @brief Random double [min,max).
inline double random_double(double min, double max) {
    return min + (max - min) * random_double();
}

/// @brief Random in unit sphere.
inline Vec3 random_in_unit_sphere() {
    while (true) {
        auto p = Vec3(random_double(-1,1), random_double(-1,1), random_double(-1,1));
        if (p.length_squared() < 1) return p;
    }
}

/// @brief Random unit vector.
inline Vec3 random_unit_vector() {
    return unit_vector(random_in_unit_sphere());
}

/// @brief Random in hemisphere.
inline Vec3 random_in_hemisphere(const Vec3& normal) {
    Vec3 in_unit_sphere = random_in_unit_sphere();
    return dot(in_unit_sphere, normal) > 0.0 ? in_unit_sphere : -in_unit_sphere;
}
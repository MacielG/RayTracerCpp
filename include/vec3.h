#pragma once

#include <cmath>
#include <iostream>
#include <random>

/// @struct Vec3
/// @brief 3D vector for points, directions, colors.
struct Vec3 {
    double x = 0, y = 0, z = 0;

    Vec3() noexcept = default;
    /// @brief Construct with components.
    Vec3(double e0, double e1, double e2) noexcept : x(e0), y(e1), z(e2) {}

    Vec3 operator-() const noexcept { return Vec3(-x, -y, -z); }
    double operator[](int i) const noexcept { return i == 0 ? x : (i == 1 ? y : z); }
    double& operator[](int i) noexcept { return i == 0 ? x : (i == 1 ? y : z); }

    Vec3& operator+=(const Vec3& v) noexcept { x += v.x; y += v.y; z += v.z; return *this; }
    Vec3& operator*=(double t) noexcept { x *= t; y *= t; z *= t; return *this; }
    Vec3& operator/=(double t) noexcept { return *this *= 1 / t; }

    /// @brief Squared length.
    double length_squared() const noexcept { return x * x + y * y + z * z; }
    /// @brief Length.
    double length() const noexcept { return std::sqrt(length_squared()); }
    /// @brief Check if near zero.
    bool near_zero() const noexcept { return std::fabs(x) < 1e-8 && std::fabs(y) < 1e-8 && std::fabs(z) < 1e-8; }

    /// @brief Random helpers.
    static Vec3 random() noexcept {
        thread_local std::mt19937_64 gen(std::random_device{}());
        thread_local std::uniform_real_distribution<double> dist(0.0, 1.0);
        return Vec3(dist(gen), dist(gen), dist(gen));
    }

    static Vec3 random(double min, double max) noexcept {
        thread_local std::mt19937_64 gen(std::random_device{}());
        std::uniform_real_distribution<double> dist(min, max);
        return Vec3(dist(gen), dist(gen), dist(gen));
    }
};

inline std::ostream& operator<<(std::ostream& out, const Vec3& v) {
    return out << v.x << ' ' << v.y << ' ' << v.z;
}

inline Vec3 operator+(const Vec3& u, const Vec3& v) noexcept { return Vec3(u.x + v.x, u.y + v.y, u.z + v.z); }
inline Vec3 operator-(const Vec3& u, const Vec3& v) noexcept { return Vec3(u.x - v.x, u.y - v.y, u.z - v.z); }
inline Vec3 operator*(const Vec3& u, const Vec3& v) noexcept { return Vec3(u.x * v.x, u.y * v.y, u.z * v.z); }
inline Vec3 operator*(double t, const Vec3& v) noexcept { return Vec3(t * v.x, t * v.y, t * v.z); }
inline Vec3 operator*(const Vec3& v, double t) noexcept { return t * v; }
inline Vec3 operator/(const Vec3& v, double t) noexcept { return (1 / t) * v; }

/// @brief Dot product.
inline double dot(const Vec3& u, const Vec3& v) noexcept { return u.x * v.x + u.y * v.y + u.z * v.z; }
/// @brief Cross product.
inline Vec3 cross(const Vec3& u, const Vec3& v) noexcept {
    return Vec3(u.y * v.z - u.z * v.y, u.z * v.x - u.x * v.z, u.x * v.y - u.y * v.x);
}
/// @brief Unit vector.
inline Vec3 unit_vector(const Vec3& v) noexcept { return v / v.length(); }
/// @brief Reflect vector.
inline Vec3 reflect(const Vec3& v, const Vec3& n) noexcept { return v - 2 * dot(v, n) * n; }
/// @brief Refract vector.
inline Vec3 refract(const Vec3& uv, const Vec3& n, double etai_over_etat) noexcept {
    auto cos_theta = std::fmin(dot(-uv, n), 1.0);
    Vec3 r_out_perp = etai_over_etat * (uv + cos_theta * n);
    Vec3 r_out_parallel = -std::sqrt(std::fabs(1.0 - r_out_perp.length_squared())) * n;
    return r_out_perp + r_out_parallel;
}
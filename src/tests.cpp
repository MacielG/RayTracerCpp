#include <iostream>

#include "../include/vec3.h"
#include "../include/ray.h"
#include "../include/hit_record.h"
#include "../include/sphere.h"
#include "../include/lambertian.h"
#include "../include/solid_color.h"

static bool almost_equal(const Vec3& a, const Vec3& b, double eps = 1e-9) {
    return std::fabs(a.x - b.x) < eps && std::fabs(a.y - b.y) < eps && std::fabs(a.z - b.z) < eps;
}

#define ASSERT(cond) if (!(cond)) { std::cerr << "Assertion failed: " << #cond << " at " << __FILE__ << ":" << __LINE__ << std::endl; return 1; }

int main() {
    // Vec3 tests
    Vec3 v1(1, 2, 3);
    Vec3 v2(4, 5, 6);
    ASSERT(almost_equal(v1 + v2, Vec3(5, 7, 9)));
    ASSERT(std::abs(dot(v1, v2) - 32.0) < 1e-9);
    ASSERT(almost_equal(cross(v1, v2), Vec3(-3, 6, -3)));

    // Ray tests
    Ray r(Vec3(0,0,0), Vec3(1,1,1));
    ASSERT(almost_equal(r.at(1), Vec3(1,1,1)));

    // Sphere tests
    auto mat = std::make_shared<Lambertian>(std::make_shared<SolidColor>(0.5, 0.5, 0.5));
    Sphere s(Vec3(0,0,-1), 0.5, mat);
    Ray ray_hit(Vec3(0,0,0), Vec3(0,0,-1));
    HitRecord rec;
    ASSERT(s.hit(ray_hit, 0.0, std::numeric_limits<double>::infinity(), rec));
    ASSERT(std::abs(rec.t - 0.5) < 1e-5);

    Ray ray_miss(Vec3(0,0,0), Vec3(1,0,0));
    ASSERT(!s.hit(ray_miss, 0.0, std::numeric_limits<double>::infinity(), rec));

    std::cout << "All tests passed!\n";
    return 0;
}
#pragma once

#ifdef USE_SIMD

#include <xmmintrin.h>
#include <cmath>
#include "vec3.h"

// Simple wrapper demonstrating how Vec3 ops could be accelerated with SSE.
// This is an optional illustrative implementation and not used by default.

inline Vec3 vec3_add_simd(const Vec3& a, const Vec3& b) noexcept {
    __m128 va = _mm_set_ps(0.0f, (float)a.z, (float)a.y, (float)a.x);
    __m128 vb = _mm_set_ps(0.0f, (float)b.z, (float)b.y, (float)b.x);
    __m128 vr = _mm_add_ps(va, vb);
    float res[4];
    _mm_store_ps(res, vr);
    return Vec3(res[0], res[1], res[2]);
}

#endif // USE_SIMD

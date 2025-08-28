#pragma once

#include "hittable.h"
#include "aabb.h"
#include <memory>
#include <vector>

/// @class BVHNode
/// @brief Node in Bounding Volume Hierarchy for ray intersection acceleration.
/// Recursively partitions hittables.
class BVHNode : public Hittable {
public:
    BVHNode() = default;

    /// @brief Construct BVH from list of hittables.
    /// @param src_objects Vector of hittables.
    /// @param start Start index.
    /// @param end End index.
    BVHNode(const std::vector<std::shared_ptr<Hittable>>& src_objects, size_t start, size_t end);

    /// @brief Ray intersection with BVH subtree.
    /// @param r Ray.
    /// @param t_min Min t.
    /// @param t_max Max t.
    /// @param rec Hit record.
    /// @return True if hit.
    bool hit(const Ray& r, double t_min, double t_max, HitRecord& rec) const noexcept override;

    /// @brief Get bounding box of node.
    /// @param output_box Output AABB.
    /// @return True if has box.
    bool bounding_box(AABB& output_box) const noexcept override { output_box = box; return true; }

private:
    std::shared_ptr<Hittable> left;
    std::shared_ptr<Hittable> right;
    AABB box;
};
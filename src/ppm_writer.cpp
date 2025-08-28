#include "../include/ppm_writer.h"
#include <fstream>
#include <algorithm>
#include <stdexcept>

namespace ppm {

void write_ppm_binary(const std::string& filename, int width, int height, const std::vector<Vec3>& framebuffer) {
    std::ofstream out(filename, std::ios::binary);
    if (!out) throw std::runtime_error("Failed to open file " + filename);

    out << "P6\n" << width << " " << height << "\n255\n";

    for (int j = height-1; j >= 0; --j) {
        for (int i = 0; i < width; ++i) {
            const Vec3& col = framebuffer[j*width + i];
            auto r = static_cast<unsigned char>(std::clamp(col.x, 0.0, 0.999) * 255.999);
            auto g = static_cast<unsigned char>(std::clamp(col.y, 0.0, 0.999) * 255.999);
            auto b = static_cast<unsigned char>(std::clamp(col.z, 0.0, 0.999) * 255.999);
            out.put(static_cast<char>(r));
            out.put(static_cast<char>(g));
            out.put(static_cast<char>(b));
        }
    }
}

} // namespace ppm
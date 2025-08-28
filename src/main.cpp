#include <iostream>
#include <vector>
#include <memory>
#include <limits>
#include <cmath>
#include <thread>
#include <mutex>
#include <atomic>
#include <queue>
#include <string>
#include <filesystem>
#include <chrono>

#include "../include/vec3.h"
#include "../include/ray.h"
#include "../include/hit_record.h"
#include "../include/hittable.h"
#include "../include/hittable_list.h"
#include "../include/sphere.h"
#include "../include/camera.h"
#include "../include/material.h"
#include "../include/lambertian.h"
#include "../include/metal.h"
#include "../include/dielectric.h"
#include "../include/diffuse_light.h"
#include "../include/texture.h"
#include "../include/solid_color.h"
#include "../include/checker_texture.h"
#include "../include/random_util.h"
#include "../include/ppm_writer.h"
#include "../include/ppm_utils.h"
#include "../include/bvh_node.h"

#ifdef USE_SDL2
#include "../include/sdl_preview.h"
#endif

Vec3 ray_color(const Ray& r, const Hittable& world, int depth) {
    HitRecord rec;

    if (depth <= 0)
        return Vec3(0, 0, 0);

    if (world.hit(r, 0.001, std::numeric_limits<double>::infinity(), rec)) {
        Vec3 emitted = rec.mat_ptr->emitted(rec.u, rec.v, rec.p);

        Ray scattered;
        Vec3 attenuation;
        if (rec.mat_ptr->scatter(r, rec, attenuation, scattered))
            return emitted + attenuation * ray_color(scattered, world, depth - 1);

        return emitted;
    }

    // Default sky gradient (improves empty/black renders)
    Vec3 unit_direction = unit_vector(r.direction);
    auto t = 0.5 * (unit_direction.y + 1.0);
    // gentle blue sky to pale horizon
    return (1.0 - t) * Vec3(0.7, 0.8, 1.0) + t * Vec3(0.9, 0.95, 1.0);
}

HittableList random_scene() {
    HittableList world;

    auto checker = std::make_shared<CheckerTexture>(
        std::make_shared<SolidColor>(0.2, 0.3, 0.1),
        std::make_shared<SolidColor>(0.9, 0.9, 0.9)
    );
    world.add(std::make_shared<Sphere>(Vec3(0, -1000, 0), 1000, std::make_shared<Lambertian>(checker)));

    // Create a varied field of spheres with differing sizes, heights and occasional emissives
    for (int a = -11; a < 11; a++) {
        for (int b = -11; b < 11; b++) {
            auto choose_mat = random_double();
            // random cluster offset to break strict grid patterns
            Vec3 center(a + 0.5 * random_double(), 0.0, b + 0.5 * random_double());

            // random radius and height
            double radius = random_double(0.1, 0.6);
            center.y = radius;

            if ((center - Vec3(4, 0.2, 0)).length() > (0.9 + radius)) {
                std::shared_ptr<Material> sphere_material;

                // occasional emissive small lights to add variety
                if (choose_mat > 0.985) {
                    auto emit_col = Vec3::random(1.0, 6.0);
                    sphere_material = std::make_shared<DiffuseLight>(std::make_shared<SolidColor>(emit_col));
                    world.add(std::make_shared<Sphere>(center, radius, sphere_material));
                    continue;
                }

                if (choose_mat < 0.7) {
                    // diffuse with textured/albedo variation
                    Vec3 albedo = Vec3::random() * Vec3::random();
                    sphere_material = std::make_shared<Lambertian>(albedo);
                    world.add(std::make_shared<Sphere>(center, radius, sphere_material));
                } else if (choose_mat < 0.92) {
                    // metal with variable fuzz
                    auto albedo = Vec3::random(0.4, 1.0);
                    auto fuzz = random_double(0.0, 0.9);
                    sphere_material = std::make_shared<Metal>(albedo, fuzz);
                    world.add(std::make_shared<Sphere>(center, radius, sphere_material));
                } else {
                    // glass with varied index
                    double ri = random_double(1.3, 2.2);
                    sphere_material = std::make_shared<Dielectric>(ri);
                    world.add(std::make_shared<Sphere>(center, radius, sphere_material));
                }
            }
        }
    }

    auto material1 = std::make_shared<Dielectric>(1.5);
    world.add(std::make_shared<Sphere>(Vec3(0, 1, 0), 1.0, material1));

    auto material2 = std::make_shared<Lambertian>(Vec3(0.4, 0.2, 0.1));
    world.add(std::make_shared<Sphere>(Vec3(-4, 1, 0), 1.0, material2));

    auto material3 = std::make_shared<Metal>(Vec3(0.7, 0.6, 0.5), 0.0);
    world.add(std::make_shared<Sphere>(Vec3(4, 1, 0), 1.0, material3));

    return world;
}

HittableList nice_scene() {
    HittableList world;
    // Ground
    world.add(std::make_shared<Sphere>(Vec3(0,-1000,0), 1000, std::make_shared<Lambertian>(std::make_shared<SolidColor>(0.5, 0.5, 0.5))));
    // Large light
    auto light = std::make_shared<DiffuseLight>(std::make_shared<SolidColor>(4,4,4));
    world.add(std::make_shared<Sphere>(Vec3(0, 7, 0), 2.0, light));
    // Three focal spheres
    world.add(std::make_shared<Sphere>(Vec3(-2,1,0), 1.0, std::make_shared<Lambertian>(Vec3(0.4,0.2,0.1))));
    world.add(std::make_shared<Sphere>(Vec3(0,1,0), 1.0, std::make_shared<Dielectric>(1.5)));
    world.add(std::make_shared<Sphere>(Vec3(2,1,0), 1.0, std::make_shared<Metal>(Vec3(0.7,0.6,0.5), 0.0)));
    return world;
}

int main(int argc, char **argv) {
    auto start = std::chrono::high_resolution_clock::now();

    // Image
    const auto aspect_ratio = 3.0 / 2.0;
    int image_width = 1200;
    int image_height = static_cast<int>(image_width / aspect_ratio);
    int samples_per_pixel = 500;
    const int max_depth = 50;
    std::string output_filename = "render.ppm";

    // Parse args (robust)
    std::string scene_name = "random";
    std::string preset = "quality";
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--width" && i + 1 < argc) image_width = std::stoi(argv[++i]);
        else if (arg == "--height" && i + 1 < argc) image_height = std::stoi(argv[++i]);
        else if (arg == "--samples" && i + 1 < argc) samples_per_pixel = std::stoi(argv[++i]);
        else if (arg == "--output" && i + 1 < argc) output_filename = argv[++i];
        else if (arg == "--scene" && i + 1 < argc) scene_name = argv[++i];
        else if (arg == "--preset" && i + 1 < argc) preset = argv[++i];
    }

    // Apply presets (defaults can be overridden by explicit width/height/samples args)
    if (preset == "fast") {
        image_width = 400; image_height = 300; samples_per_pixel = 50;
    } else if (preset == "preview") {
        image_width = 600; image_height = 400; samples_per_pixel = 100;
    } else if (preset == "quality") {
        // keep defaults
    }

    // World selection
    HittableList world;
    if (scene_name == "random") world = random_scene();
    else if (scene_name == "nice") world = nice_scene();
    else world = random_scene();

    // If the world is empty (e.g., malformed scene), provide a safe fallback
    // with a ground and a small emissive light so render isn't completely dark.
    if (world.empty()) {
        auto ground = std::make_shared<Lambertian>(Vec3(0.5, 0.5, 0.5));
        world.add(std::make_shared<Sphere>(Vec3(0, -1000, 0), 1000, ground));
        auto light = std::make_shared<DiffuseLight>(std::make_shared<SolidColor>(4, 4, 4));
        world.add(std::make_shared<Sphere>(Vec3(0, 7, 0), 2.0, light));
        std::clog << "Warning: world was empty, inserting fallback ground and light.\n";
    }

    // Camera
    Vec3 lookfrom(13, 2, 3);
    Vec3 lookat(0, 0, 0);
    Vec3 vup(0, 1, 0);
    auto dist_to_focus = 10.0;
    auto aperture = 0.1;
    auto vfov = 20.0;

    // small camera randomness when using random scene to vary compositions
    if (scene_name == "random") {
        lookfrom = Vec3(13 * random_double(0.7,1.3), 2.0 * random_double(0.5,1.5), 3 * random_double(0.7,1.3));
        lookat = Vec3(random_double(-1.0,1.0), random_double(0.0,1.0), random_double(-1.0,1.0));
        dist_to_focus = (lookfrom - lookat).length();
        aperture = random_double(0.0, 0.5);
        vfov = random_double(10.0, 30.0);
    }

    Camera cam(lookfrom, lookat, vup, vfov, aspect_ratio, aperture, dist_to_focus);

    // Render
    std::vector<Vec3> framebuffer(image_width * image_height);

    const int tile_size = 32;
    const int num_tiles_x = (image_width + tile_size - 1) / tile_size;
    const int num_tiles_y = (image_height + tile_size - 1) / tile_size;
    const int num_tiles = num_tiles_x * num_tiles_y;

    std::atomic<int> next_tile(0);
    std::atomic<int> tiles_completed(0);
    std::mutex cout_mutex;

    auto worker = [&]() {
        while (true) {
            int idx = next_tile.fetch_add(1);
            if (idx >= num_tiles) break;
            int tile_x = idx % num_tiles_x;
            int tile_y = idx / num_tiles_x;

            int x_start = tile_x * tile_size;
            int y_start = tile_y * tile_size;
            int x_end = std::min(x_start + tile_size, image_width);
            int y_end = std::min(y_start + tile_size, image_height);

            for (int j = y_start; j < y_end; ++j) {
                for (int i = x_start; i < x_end; ++i) {
                    Vec3 pixel_color(0, 0, 0);
                    for (int s = 0; s < samples_per_pixel; ++s) {
                        auto u = (i + random_double()) / (image_width - 1);
                        auto v = (j + random_double()) / (image_height - 1);
                        Ray r = cam.get_ray(u, v);
                        pixel_color += ray_color(r, world, max_depth);
                    }
                    write_color(framebuffer.data() + (j * image_width + i), pixel_color, samples_per_pixel);
                }
            }

            int completed = ++tiles_completed;
            {
                std::lock_guard<std::mutex> lock(cout_mutex);
                std::clog << "\rTiles: " << completed << "/" << num_tiles << std::flush;
            }
        }
    };

    unsigned int thread_count = std::max(1u, std::thread::hardware_concurrency());
    std::vector<std::thread> workers;
    workers.reserve(thread_count);
    for (unsigned int t = 0; t < thread_count; ++t) workers.emplace_back(worker);
    for (auto& w : workers) w.join();

    std::clog << "\nDone.\n";

    // Ensure output directory exists and normalize output path
    std::filesystem::path outp(output_filename);
    if (outp.parent_path().empty()) {
        std::filesystem::create_directories("output");
        outp = std::filesystem::path("output") / outp.filename();
    } else {
        std::filesystem::create_directories(outp.parent_path());
    }

    // Write framebuffer using ppm utility (binary P6)
    std::vector<Vec3> fbvec(framebuffer.begin(), framebuffer.end());
    ppm::write_ppm_binary(outp.string(), image_width, image_height, fbvec);

    auto stop = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::seconds>(stop - start);
    std::clog << "Render time: " << duration.count() << " seconds.\n";

    return 0;
}
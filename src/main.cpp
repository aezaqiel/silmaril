#include <vector>
#include <fstream>

#include <vector/vec2.hpp>
#include <vector/vec3.hpp>

auto main() -> int
{
    using namespace silmaril;

    usize constexpr width = 1280;
    usize constexpr height = 720;
    usize constexpr samples = 32;

    std::vector<Vec3> accumulator(width * height, Vec3::zeros());
    std::vector<Vec3> framebuffer(width * height, Vec3::zeros());

    for (usize j = 0; j < height; ++j) {
        for (usize i = 0; i < width; ++i) {
            for (usize s = 1; s <= samples; ++s) {
                f64 const u = static_cast<f64>(i) / static_cast<f64>(width - 1);
                f64 const v = static_cast<f64>(j) / static_cast<f64>(height - 1);
                f64 const w = 0.25;

                usize const index = (i + j * width);

                accumulator[index] += { u, v, w };
                framebuffer[index] = accumulator[index] / s;
            }
        }
    }

    std::ofstream output("image.ppm", std::ios::binary);
    if (output.is_open()) {
        output << std::format("P3\n{} {}\n255\n", width, height);
        for (const auto& [r, g, b]: framebuffer) {
            u8 const ur = static_cast<u8>(r * 255.0f);
            u8 const ug = static_cast<u8>(g * 255.0f);
            u8 const ub = static_cast<u8>(b * 255.0f);
            output << std::format("{} {} {}\n", ur, ug, ub);
        }
        output.close();
    }
}

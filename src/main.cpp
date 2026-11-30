#include <print>

#include <vector/vec2.hpp>
#include <vector/vec3.hpp>

auto main() -> int
{
    using namespace silmaril;

    auto a = Vec3::ones();
    auto b = Vec2::splat(2.0);

    std::println("{}", a);
    std::println("{}", b);
}

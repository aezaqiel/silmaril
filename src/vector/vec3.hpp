#pragma once

#include <utility>
#include <cmath>
#include <limits>
#include <format>

#include "types.hpp"
#include "core.hpp"

namespace silmaril {

    struct Vec3
    {
        f64 x { 0.0 };
        f64 y { 0.0 };
        f64 z { 0.0 };

        inline static constexpr auto zeros() -> Vec3 { return { 0.0, 0.0, 0.0 }; }
        inline static constexpr auto ones() -> Vec3 { return { 1.0, 1.0, 1.0 }; }
        inline static constexpr auto splat(f64 scalar) -> Vec3 { return { scalar, scalar, scalar }; }

        template <typename Self>
        inline constexpr auto&& operator[](this Self&& self, usize i)
        {
            switch (i) {
                case 0: return std::forward_like<Self>(self.x);
                case 1: return std::forward_like<Self>(self.y);
                case 2: return std::forward_like<Self>(self.z);
                default: std::unreachable();
            }
        }

        inline constexpr auto operator==(const Vec3&) const -> bool = default;

        inline constexpr auto operator+() const -> Vec3 { return *this; }
        inline constexpr auto operator-() const -> Vec3 { return { -x, -y, -z }; }

        inline constexpr auto operator+=(const Vec3& rhs) -> Vec3&
        {
            x += rhs.x;
            y += rhs.y;
            z += rhs.z;
            return *this;
        }

        inline constexpr auto operator-=(const Vec3& rhs) -> Vec3&
        {
            x -= rhs.x;
            y -= rhs.y;
            z -= rhs.z;
            return *this;
        }

        inline constexpr auto operator*=(const Vec3& rhs) -> Vec3&
        {
            x *= rhs.x;
            y *= rhs.y;
            z *= rhs.z;
            return *this;
        }

        inline constexpr auto operator/=(const Vec3& rhs) -> Vec3&
        {
            x /= rhs.x;
            y /= rhs.y;
            z /= rhs.z;
            return *this;
        }

        inline constexpr auto operator+=(f64 rhs) -> Vec3&
        {
            x += rhs;
            y += rhs;
            z += rhs;
            return *this;
        }

        inline constexpr auto operator-=(f64 rhs) -> Vec3&
        {
            x -= rhs;
            y -= rhs;
            z -= rhs;
            return *this;
        }

        inline constexpr auto operator*=(f64 rhs) -> Vec3&
        {
            x *= rhs;
            y *= rhs;
            z *= rhs;
            return *this;
        }

        inline constexpr auto operator/=(f64 rhs) -> Vec3&
        {
            f64 const inv = static_cast<f64>(1.0) / rhs;
            x *= inv;
            y *= inv;
            z *= inv;
            return *this;
        }

        friend inline constexpr auto operator+(Vec3 lhs, const Vec3& rhs) -> Vec3 { return lhs += rhs; }
        friend inline constexpr auto operator-(Vec3 lhs, const Vec3& rhs) -> Vec3 { return lhs -= rhs; }
        friend inline constexpr auto operator*(Vec3 lhs, const Vec3& rhs) -> Vec3 { return lhs *= rhs; }
        friend inline constexpr auto operator/(Vec3 lhs, const Vec3& rhs) -> Vec3 { return lhs /= rhs; }
        friend inline constexpr auto operator*(Vec3 lhs, f64 rhs) -> Vec3 { return lhs *= rhs; }
        friend inline constexpr auto operator*(f64 lhs, Vec3 rhs) -> Vec3 { return rhs *= lhs; }
        friend inline constexpr auto operator/(Vec3 lhs, f64 rhs) -> Vec3 { return lhs /= rhs; }

        inline constexpr auto isfinite() const -> bool
        {
            return std::isfinite(x) && std::isfinite(y) && std::isfinite(z);
        }

        inline constexpr auto isnan() const -> bool
        {
            return std::isnan(x) || std::isnan(y) || std::isnan(z);
        }

        inline constexpr auto near_zero(f64 eps = std::numeric_limits<f64>::epsilon()) const -> bool
        {
            return (std::abs(x) < eps) && (std::abs(y) < eps) && (std::abs(z) < eps);
        }
    };

    inline constexpr auto dot(const Vec3& a, const Vec3& b) -> f64
    {
            return a.x * b.x + a.y * b.y + a.z * b.z;
    }

    inline constexpr auto cross(const Vec3& a, const Vec3& b) -> Vec3
    {
        return {
            difference_of_products(a.y, b.z, a.z, b.y),
            difference_of_products(a.z, b.x, a.x, b.z),
            difference_of_products(a.x, b.y, a.y, b.x)
        };
    }

    inline constexpr auto length2(const Vec3& v) -> f64
    {
        return dot(v, v);
    }

    inline constexpr auto length(const Vec3& v) -> f64
    {
        return std::sqrt(length2(v));
    }

    inline auto distance(const Vec3& a, const Vec3& b) -> f64
    {
        return length(a - b);
    }

    inline auto distance2(const Vec3& a, const Vec3& b) -> f64
    {
        return length2(a - b);
    }

    inline auto normalize(const Vec3& v) -> Vec3
    {
        f64 const len = length(v);
        if (len <= 0.0) return Vec3::zeros();
        return v / len;
    }

}

template <>
struct std::formatter<silmaril::Vec3> : std::formatter<silmaril::f64>
{
    auto format(const silmaril::Vec3& v, std::format_context& ctx) const
    {
        auto out = ctx.out();
        *out++ = '(';
        ctx.advance_to(out);
        out = std::formatter<silmaril::f64>::format(v.x, ctx);
        out = std::format_to(out, ", ");
        ctx.advance_to(out);
        out = std::formatter<silmaril::f64>::format(v.y, ctx);
        out = std::format_to(out, ", ");
        ctx.advance_to(out);
        out = std::formatter<silmaril::f64>::format(v.z, ctx);
        *out++ = ')';
        return out;
    }
};

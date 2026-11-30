#pragma once

#include <utility>
#include <cmath>
#include <limits>
#include <format>

#include "types.hpp"
#include "core.hpp"

namespace silmaril {

    struct Vec2
    {
        f64 x { 0.0 };
        f64 y { 0.0 };

        inline static constexpr auto zeros() -> Vec2 { return { 0.0, 0.0 }; }
        inline static constexpr auto ones() -> Vec2 { return { 1.0, 1.0 }; }
        inline static constexpr auto splat(f64 scalar) -> Vec2 { return { scalar, scalar }; }

        template <typename Self>
        inline constexpr auto&& operator[](this Self&& self, usize i)
        {
            switch (i) {
                case 0: return std::forward_like<Self>(self.x);
                case 1: return std::forward_like<Self>(self.y);
                default: std::unreachable();
            }
        }

        inline constexpr auto operator==(const Vec2&) const -> bool = default;

        inline constexpr auto operator+() const -> Vec2 { return *this; }
        inline constexpr auto operator-() const -> Vec2 { return { -x, -y }; }

        inline constexpr auto operator+=(const Vec2& rhs) -> Vec2&
        {
            x += rhs.x;
            y += rhs.y;
            return *this;
        }

        inline constexpr auto operator-=(const Vec2& rhs) -> Vec2&
        {
            x -= rhs.x;
            y -= rhs.y;
            return *this;
        }

        inline constexpr auto operator*=(const Vec2& rhs) -> Vec2&
        {
            x *= rhs.x;
            y *= rhs.y;
            return *this;
        }

        inline constexpr auto operator/=(const Vec2& rhs) -> Vec2&
        {
            x /= rhs.x;
            y /= rhs.y;
            return *this;
        }

        inline constexpr auto operator+=(f64 rhs) -> Vec2&
        {
            x += rhs;
            y += rhs;
            return *this;
        }

        inline constexpr auto operator-=(f64 rhs) -> Vec2&
        {
            x -= rhs;
            y -= rhs;
            return *this;
        }

        inline constexpr auto operator*=(f64 rhs) -> Vec2&
        {
            x *= rhs;
            y *= rhs;
            return *this;
        }

        inline constexpr auto operator/=(f64 rhs) -> Vec2&
        {
            f64 const inv = static_cast<f64>(1.0) / rhs;
            x *= inv;
            y *= inv;
            return *this;
        }

        friend inline constexpr auto operator+(Vec2 lhs, const Vec2& rhs) -> Vec2 { return lhs += rhs; }
        friend inline constexpr auto operator-(Vec2 lhs, const Vec2& rhs) -> Vec2 { return lhs -= rhs; }
        friend inline constexpr auto operator*(Vec2 lhs, const Vec2& rhs) -> Vec2 { return lhs *= rhs; }
        friend inline constexpr auto operator/(Vec2 lhs, const Vec2& rhs) -> Vec2 { return lhs /= rhs; }
        friend inline constexpr auto operator*(Vec2 lhs, f64 rhs) -> Vec2 { return lhs *= rhs; }
        friend inline constexpr auto operator*(f64 lhs, Vec2 rhs) -> Vec2 { return rhs *= lhs; }
        friend inline constexpr auto operator/(Vec2 lhs, f64 rhs) -> Vec2 { return lhs /= rhs; }

        inline constexpr auto isfinite() const -> bool
        {
            return std::isfinite(x) && std::isfinite(y);
        }

        inline constexpr auto isnan() const -> bool
        {
            return std::isnan(x) || std::isnan(y);
        }

        inline constexpr auto near_zero(f64 eps = std::numeric_limits<f64>::epsilon()) const -> bool
        {
            return (std::abs(x) < eps) && (std::abs(y) < eps);
        }
    };

    inline constexpr auto dot(const Vec2& a, const Vec2& b) -> f64
    {
            return a.x * b.x + a.y * b.y;
    }

    inline constexpr auto cross(const Vec2& a, const Vec2& b) -> f64
    {
        return difference_of_products(a.x, b.y, a.y, b.x);
    }

    inline constexpr auto length2(const Vec2& v) -> f64
    {
        return dot(v, v);
    }

    inline constexpr auto length(const Vec2& v) -> f64
    {
        return std::sqrt(length2(v));
    }

    inline auto distance(const Vec2& a, const Vec2& b) -> f64
    {
        return length(a - b);
    }

    inline auto distance2(const Vec2& a, const Vec2& b) -> f64
    {
        return length2(a - b);
    }

    inline auto normalize(const Vec2& v) -> Vec2
    {
        f64 const len = length(v);
        if (len <= 0.0) return Vec2::zeros();
        return v / len;
    }

}

template <>
struct std::formatter<silmaril::Vec2> : std::formatter<silmaril::f64>
{
    auto format(const silmaril::Vec2& v, std::format_context& ctx) const
    {
        auto out = ctx.out();
        *out++ = '(';
        ctx.advance_to(out);
        out = std::formatter<silmaril::f64>::format(v.x, ctx);
        out = std::format_to(out, ", ");
        ctx.advance_to(out);
        out = std::formatter<silmaril::f64>::format(v.y, ctx);
        *out++ = ')';
        return out;
    }
};

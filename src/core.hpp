#pragma once

#include <cmath>

#include "types.hpp"

namespace silmaril {

    inline constexpr auto difference_of_products(f64 a, f64 b, f64 c, f64 d) -> f64
    {
        if consteval {
            return a * b - c * d;
        } else {
            f64 const cd = c * d;
            f64 const err = std::fma(-c, d, cd);
            f64 const dop = std::fma(a, b, -cd);
            return dop + err;
        }
    }

}

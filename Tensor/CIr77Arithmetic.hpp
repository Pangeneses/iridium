#pragma once

// CIr77Arithmetic -- functions on the CIr77Z integer types.
// Header-only, standard C++20. Part of Ir77Tensor.
//
//   ZPositivePower     base ^ pow, every step checked
//   ZPositiveCyclic    z / n when n divides z exactly
//
// Errors throw: std::overflow_error for arithmetic, std::domain_error for a negative power,
// std::runtime_error for division by zero.

#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <type_traits>

#include "CIr77Integer.hpp"

namespace CIr77TENSOR {

// ── Arithmetic ───────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────

// base ^ pow by squaring, every step checked
template <ASSERT_CIr77Z T = CIr77ZPOSITIVE<std::uint64_t>>
T ZPositivePower(T const& base, T const& pow) {
    using V = typename T::value_type;

    if (pow() < 0) throw std::domain_error{"ZPositivePower: negative power."};

    V b = base(), p = pow(), q = 1;

    while (p != 0) {
        if (p & 1) {
            if (detail::MulOverflows(q, b)) throw std::overflow_error{"ZPositivePower overflow."};
            q = static_cast<V>(q * b);
        }
        p = static_cast<V>(p >> 1);
        if (p != 0) {
            if (detail::MulOverflows(b, b)) throw std::overflow_error{"ZPositivePower overflow."};
            b = static_cast<V>(b * b);
        }
    }
    return T{q};
}

// z / n when n divides z exactly, otherwise nothing
template <ASSERT_CIr77Z T = CIr77ZPOSITIVE<std::uint64_t>>
std::optional<T> ZPositiveCyclic(T const& z, T const& n) {
    using V = typename T::value_type;

    if (n() == 0) throw std::runtime_error{"ZPositiveCyclic: division by zero."};
    if constexpr (std::is_signed_v<V>)
        if (z() == std::numeric_limits<V>::min() && n() == -1) return std::nullopt;
    if (z() % n() != 0) return std::nullopt;

    V const q = static_cast<V>(z() / n());
    if (q < T::Least || q > T::Greatest) return std::nullopt;

    return T{q};
}

}  // namespace CIr77TENSOR

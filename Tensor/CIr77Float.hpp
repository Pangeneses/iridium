#pragma once

// CIr77Float -- IEEE-754 field access and checked floating point.
// Header-only, standard C++20. Part of Ir77Tensor.
//
//   CIr77MANTISSA<T>   sign, exponent and significand of a float, double or long double
//   CIr77PRECISION<T>  a float, double or long double whose arithmetic throws instead of reaching inf or NaN
//
// Errors throw: std::overflow_error for arithmetic that leaves the finite numbers or a field out of range,
// std::runtime_error for division by zero.

#include <bit>
#include <cmath>
#include <compare>
#include <cstdint>
#include <cstring>
#include <limits>
#include <stdexcept>
#include <string>
#include <type_traits>

namespace CIr77TENSOR {

// ── Concepts ─────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────

template <typename T>
concept assert_precision = std::is_same_v<T, float> || std::is_same_v<T, double> || std::is_same_v<T, long double>;

// ── CIr77MANTISSA: the fields of an IEEE-754 value ───────────────────────────────────────────────────────────────────────────────────────

namespace detail {

// the layout of each floating type: stored significand bits, exponent bits, bias, and whether the leading 1 is stored (x87)
template <assert_precision T>
struct FloatLayout;

template <>
struct FloatLayout<float> {
    using bits_type = std::uint32_t;
    using exponent_type = std::uint8_t;
    static constexpr int SignificandBits = 23;
    static constexpr int ExponentBits = 8;
    static constexpr bool ExplicitLead = false;
};

template <>
struct FloatLayout<double> {
    using bits_type = std::uint64_t;
    using exponent_type = std::uint16_t;
    static constexpr int SignificandBits = 52;
    static constexpr int ExponentBits = 11;
    static constexpr bool ExplicitLead = false;
};

// long double: the same as double where it is double, or the x87 80-bit format
template <>
struct FloatLayout<long double> {
    static constexpr bool IsDouble = std::numeric_limits<long double>::digits == 53;

    using bits_type = std::uint64_t;
    using exponent_type = std::uint16_t;
    static constexpr int SignificandBits = IsDouble ? 52 : 64;
    static constexpr int ExponentBits = IsDouble ? 11 : 15;
    static constexpr bool ExplicitLead = !IsDouble;
};

}  // namespace detail

template <typename T>
class CIr77MANTISSA {
    static_assert(assert_precision<T>, "CIr77MANTISSA<T> needs float, double or long double.");
    static_assert(!std::is_same_v<T, long double> || std::numeric_limits<long double>::digits == 53 ||
                      std::numeric_limits<long double>::digits == 64,
                  "CIr77MANTISSA<long double> supports a 64-bit or an x87 80-bit long double.");

    using layout = detail::FloatLayout<T>;

   public:
    using bits_type = typename layout::bits_type;
    using exponent_type = typename layout::exponent_type;

    static constexpr int SignificandBits = layout::SignificandBits;
    static constexpr int ExponentBits = layout::ExponentBits;
    static constexpr exponent_type ExponentMax = static_cast<exponent_type>((1u << ExponentBits) - 1);
    static constexpr exponent_type Bias = static_cast<exponent_type>((1u << (ExponentBits - 1)) - 1);
    static constexpr bits_type SignificandMax =
        SignificandBits == 64 ? ~bits_type{0} : static_cast<bits_type>((bits_type{1} << SignificandBits) - 1);

   public:
    CIr77MANTISSA() = default;

    CIr77MANTISSA(T const& x) { Decompose(x); }

    CIr77MANTISSA(bool sign, bits_type const& mantissa, exponent_type const& exponent) : SignBit{sign} {
        Mantissa(mantissa);
        Exponent(exponent);
    }

   public:
    CIr77MANTISSA& operator=(T const& x) {
        Decompose(x);
        return *this;
    }

    // the value the fields make
    T operator()() const { return Compose(); }

    T Absolute() const { return std::fabs(Compose()); }

    T Floor() const { return std::floor(Compose()); }

    // the part after the decimal point: x - Floor(x)
    T Decimal() const { return Compose() - Floor(); }

    bool IsZero() const { return Shift == 0 && Significand == 0; }

    bool IsPositive() const { return !SignBit && !IsZero(); }

    bool IsNegative() const { return SignBit && !IsZero(); }

    bool IsNonNegative() const { return !SignBit || IsZero(); }

    bool IsNonPositive() const { return SignBit || IsZero(); }

    bool IsInteger() const {
        T const x = Compose();
        return std::isfinite(x) && std::trunc(x) == x;
    }

    // finite and not an integer
    bool IsReal() const { return std::isfinite(Compose()) && !IsInteger(); }

    bool IsInfinite() const { return std::isinf(Compose()); }

    bool IsMaximum() const { return Compose() == std::numeric_limits<T>::max(); }

    bool IsMinimum() const { return Compose() == std::numeric_limits<T>::lowest(); }

    bool& Sign() { return SignBit; }

    bool Sign() const { return SignBit; }

    // the stored significand bits, without the implicit leading 1 (x87: with its explicit one)
    void Mantissa(bits_type const& x) {
        if (x > SignificandMax) throw std::overflow_error{"Mantissa out of range."};
        Significand = x;
    }

    bits_type Mantissa() const { return Significand; }

    // the biased exponent
    void Exponent(exponent_type const& x) {
        if (x > ExponentMax) throw std::overflow_error{"Exponent out of range."};
        Shift = x;
    }

    exponent_type Exponent() const { return Shift; }

   private:
    void Decompose(T const& x) {
        if constexpr (std::is_same_v<T, long double> && layout::ExplicitLead) {
            // x87: 64-bit significand, then 15-bit exponent and the sign in the next two bytes (little-endian)
            unsigned char bytes[sizeof(long double)]{};
            std::memcpy(bytes, &x, sizeof(long double));

            std::uint64_t significand{};
            std::memcpy(&significand, bytes, 8);

            std::uint16_t top{};
            std::memcpy(&top, bytes + 8, 2);

            SignBit = (top & 0x8000u) != 0;
            Shift = static_cast<exponent_type>(top & 0x7FFFu);
            Significand = significand;
        } else {
            using D = std::conditional_t<std::is_same_v<T, long double>, double, T>;
            bits_type const bits = std::bit_cast<bits_type>(static_cast<D>(x));

            SignBit = (bits >> (SignificandBits + ExponentBits)) != 0;
            Shift = static_cast<exponent_type>((bits >> SignificandBits) & ExponentMax);
            Significand = static_cast<bits_type>(bits & SignificandMax);
        }
    }

    T Compose() const {
        if constexpr (std::is_same_v<T, long double> && layout::ExplicitLead) {
            unsigned char bytes[sizeof(long double)]{};

            std::uint64_t const significand = Significand;
            std::memcpy(bytes, &significand, 8);

            std::uint16_t const top = static_cast<std::uint16_t>((SignBit ? 0x8000u : 0u) | Shift);
            std::memcpy(bytes + 8, &top, 2);

            long double x{};
            std::memcpy(&x, bytes, sizeof(long double));
            return x;
        } else {
            using D = std::conditional_t<std::is_same_v<T, long double>, double, T>;
            bits_type const bits = static_cast<bits_type>((static_cast<bits_type>(SignBit) << (SignificandBits + ExponentBits)) |
                                                          (static_cast<bits_type>(Shift) << SignificandBits) | Significand);
            return static_cast<T>(std::bit_cast<D>(bits));
        }
    }

   private:
    bool SignBit{false};

    bits_type Significand{0};

    exponent_type Shift{0};
};

// ── CIr77PRECISION: floating point that throws instead of overflowing ────────────────────────────────────────────────────────────────────

template <typename T>
class CIr77PRECISION {
    static_assert(assert_precision<T>, "CIr77PRECISION<T> needs float, double or long double.");

   public:
    using value_type = T;

   public:
    constexpr CIr77PRECISION() = default;

    constexpr CIr77PRECISION(T const& x) : Data{x} {}

    constexpr CIr77PRECISION(CIr77PRECISION const& x) = default;

    constexpr CIr77PRECISION& operator=(CIr77PRECISION const& x) = default;

    constexpr CIr77PRECISION& operator=(T const& x) {
        Data = x;
        return *this;
    }

    constexpr T operator()() const { return Data; }

    CIr77PRECISION operator[](int) const = delete;

    // ── increment and decrement ──────────────────────────────────

    CIr77PRECISION& operator++() { return *this = *this + CIr77PRECISION{T{1}}; }

    CIr77PRECISION operator++(int) {
        CIr77PRECISION before{*this};
        ++*this;
        return before;
    }

    CIr77PRECISION& operator--() { return *this = *this - CIr77PRECISION{T{1}}; }

    CIr77PRECISION operator--(int) {
        CIr77PRECISION before{*this};
        --*this;
        return before;
    }

    // ── arithmetic ───────────────────────────────────────────────

    constexpr CIr77PRECISION operator+() const { return *this; }

    constexpr CIr77PRECISION operator-() const { return CIr77PRECISION{-Data}; }

    CIr77PRECISION operator+(CIr77PRECISION const& x) const { return Checked(Data + x.Data, x, "addition"); }

    CIr77PRECISION operator-(CIr77PRECISION const& x) const { return Checked(Data - x.Data, x, "subtraction"); }

    CIr77PRECISION operator*(CIr77PRECISION const& x) const { return Checked(Data * x.Data, x, "multiplication"); }

    CIr77PRECISION operator/(CIr77PRECISION const& x) const {
        if (x.Data == T{0}) throw std::runtime_error{"Precision division by zero."};
        return Checked(Data / x.Data, x, "division");
    }

    // the remainder of Data / x, with Data's sign (std::fmod)
    CIr77PRECISION operator%(CIr77PRECISION const& x) const {
        if (x.Data == T{0}) throw std::runtime_error{"Precision division by zero."};
        return Checked(std::fmod(Data, x.Data), x, "remainder");
    }

    // ── no bitwise or logical operators on a real ────────────────

    CIr77PRECISION operator~() const = delete;
    CIr77PRECISION operator&(CIr77PRECISION const&) const = delete;
    CIr77PRECISION operator|(CIr77PRECISION const&) const = delete;
    CIr77PRECISION operator^(CIr77PRECISION const&) const = delete;
    CIr77PRECISION operator>>(CIr77PRECISION const&) const = delete;
    CIr77PRECISION operator<<(CIr77PRECISION const&) const = delete;
    bool operator!() const = delete;
    bool operator&&(CIr77PRECISION const&) const = delete;
    bool operator||(CIr77PRECISION const&) const = delete;

    // ── comparison ───────────────────────────────────────────────

    constexpr bool operator==(CIr77PRECISION const& x) const { return Data == x.Data; }

    constexpr std::partial_ordering operator<=>(CIr77PRECISION const& x) const { return Data <=> x.Data; }

    // ── compound assignment ──────────────────────────────────────

    CIr77PRECISION& operator+=(CIr77PRECISION const& x) { return *this = *this + x; }
    CIr77PRECISION& operator-=(CIr77PRECISION const& x) { return *this = *this - x; }
    CIr77PRECISION& operator*=(CIr77PRECISION const& x) { return *this = *this * x; }
    CIr77PRECISION& operator/=(CIr77PRECISION const& x) { return *this = *this / x; }
    CIr77PRECISION& operator%=(CIr77PRECISION const& x) { return *this = *this % x; }

    CIr77PRECISION& operator&=(CIr77PRECISION const&) = delete;
    CIr77PRECISION& operator|=(CIr77PRECISION const&) = delete;
    CIr77PRECISION& operator^=(CIr77PRECISION const&) = delete;
    CIr77PRECISION& operator>>=(CIr77PRECISION const&) = delete;
    CIr77PRECISION& operator<<=(CIr77PRECISION const&) = delete;

    // ── access ───────────────────────────────────────────────────

    CIr77MANTISSA<T> Radix() const { return CIr77MANTISSA<T>{Data}; }

    constexpr CIr77PRECISION Abs() const { return CIr77PRECISION{Data < T{0} ? -Data : Data}; }

   private:
    // finite operands must give a finite result
    CIr77PRECISION Checked(T const& result, CIr77PRECISION const& x, char const* what) const {
        if (std::isfinite(Data) && std::isfinite(x.Data) && !std::isfinite(result))
            throw std::overflow_error{std::string{"Precision "} + what + " overflow."};
        return CIr77PRECISION{result};
    }

   private:
    T Data{0};
};

template <typename T>
concept ASSERT_CIr77PRECISION =
    std::is_same_v<T, CIr77PRECISION<float>> || std::is_same_v<T, CIr77PRECISION<double>> || std::is_same_v<T, CIr77PRECISION<long double>>;

}  // namespace CIr77TENSOR

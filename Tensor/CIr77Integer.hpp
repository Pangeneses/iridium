#pragma once

// CIr77Integer -- checked integer types.
// Header-only, standard C++20. Part of Ir77Tensor.
//
//   CIr77ZINTEGER<T>   signed T, all of Z                  T in int8_t .. int64_t
//   CIr77ZNEGATIVE<T>  signed T, Z < 0
//   CIr77ZNONPOS<T>    signed T, Z <= 0
//   CIr77ZNONNEG<T>    unsigned T, Z >= 0                  T in uint8_t .. uint64_t
//   CIr77ZPOSITIVE<T>  unsigned T, Z > 0
//
// CIr77MANTISSA and CIr77PRECISION are in CIr77Float.hpp, CIr77BUFFER in CIr77Buffer.hpp, CIr77BITSTREAM in CIr77Bitstream.hpp,
// ZPositivePower and ZPositiveCyclic in CIr77Arithmetic.hpp.
//
// Every operation that would leave a type's set throws: std::overflow_error for arithmetic,
// std::domain_error for a value that isn't in the set, std::runtime_error for division by zero,
// std::out_of_range for an index.

#include <compare>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>

#include "CIr77Float.hpp"

namespace CIr77TENSOR {

// ── Concepts ─────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────

template <typename T>
concept assert_char = std::is_same_v<T, char> || std::is_same_v<T, unsigned char>;

template <typename T>
concept assert_char_array = std::is_same_v<T, char* const> || std::is_same_v<T, unsigned char* const>;

template <typename T>
concept assert_signed_int = std::is_same_v<T, std::int8_t> || std::is_same_v<T, std::int16_t> || std::is_same_v<T, std::int32_t> ||
                            std::is_same_v<T, std::int64_t>;

template <typename T>
concept assert_unsigned_int = std::is_same_v<T, std::uint8_t> || std::is_same_v<T, std::uint16_t> || std::is_same_v<T, std::uint32_t> ||
                              std::is_same_v<T, std::uint64_t>;

template <typename T>
concept assert_integer = assert_signed_int<T> || assert_unsigned_int<T>;

template <typename T>
concept assert_size_t = std::is_same_v<T, std::size_t>;

template <typename T>
concept assert_standard_int = std::is_integral_v<T> && !std::is_same_v<T, bool> && !std::is_same_v<T, char> && !std::is_same_v<T, wchar_t> &&
                              !std::is_same_v<T, char8_t> && !std::is_same_v<T, char16_t> && !std::is_same_v<T, char32_t>;

// ── Checked integer arithmetic ───────────────────────────────────────────────────────────────────────────────────────────────────────────

namespace detail {

template <assert_integer T>
constexpr bool AddOverflows(T a, T b) {
    if constexpr (std::is_signed_v<T>)
        return (b > 0 && a > std::numeric_limits<T>::max() - b) || (b < 0 && a < std::numeric_limits<T>::min() - b);
    else
        return a > std::numeric_limits<T>::max() - b;
}

template <assert_integer T>
constexpr bool SubOverflows(T a, T b) {
    if constexpr (std::is_signed_v<T>)
        return (b < 0 && a > std::numeric_limits<T>::max() + b) || (b > 0 && a < std::numeric_limits<T>::min() + b);
    else
        return a < b;
}

template <assert_integer T>
constexpr bool MulOverflows(T a, T b) {
    if (a == 0 || b == 0) return false;

    if constexpr (std::is_signed_v<T>) {
        constexpr T max = std::numeric_limits<T>::max(), min = std::numeric_limits<T>::min();

        if (a > 0) return b > 0 ? a > max / b : b < min / a;
        return b > 0 ? a < min / b : (a != 0 && b < max / a);
    } else {
        return a > std::numeric_limits<T>::max() / b;
    }
}

// |x| without overflow, for any T
template <assert_integer T>
constexpr std::make_unsigned_t<T> Magnitude(T x) {
    using U = std::make_unsigned_t<T>;
    if constexpr (std::is_signed_v<T>)
        return x < 0 ? static_cast<U>(U{0} - static_cast<U>(x)) : static_cast<U>(x);
    else
        return x;
}

}  // namespace detail

// ── The number sets ──────────────────────────────────────────────────────────────────────────────────────────────────────────────────────

// a set is its least and greatest member and the value a default-constructed member takes
template <assert_integer T>
struct CIr77SetZInteger {
    static constexpr T Least = std::numeric_limits<T>::min();
    static constexpr T Greatest = std::numeric_limits<T>::max();
    static constexpr T Default = 0;
    static constexpr char const* Name = "ZInteger";
};

template <assert_integer T>
struct CIr77SetZNegative {
    static constexpr T Least = std::numeric_limits<T>::min();
    static constexpr T Greatest = -1;
    static constexpr T Default = -1;
    static constexpr char const* Name = "ZNegative";
};

template <assert_integer T>
struct CIr77SetZNonPos {
    static constexpr T Least = std::numeric_limits<T>::min();
    static constexpr T Greatest = 0;
    static constexpr T Default = 0;
    static constexpr char const* Name = "ZNonPos";
};

template <assert_integer T>
struct CIr77SetZNonNeg {
    static constexpr T Least = 0;
    static constexpr T Greatest = std::numeric_limits<T>::max();
    static constexpr T Default = 0;
    static constexpr char const* Name = "ZNonNeg";
};

template <assert_integer T>
struct CIr77SetZPositive {
    static constexpr T Least = 1;
    static constexpr T Greatest = std::numeric_limits<T>::max();
    static constexpr T Default = 1;
    static constexpr char const* Name = "ZPositive";
};

// ── CIr77Z: one integer type for every set ───────────────────────────────────────────────────────────────────────────────────────────────

template <assert_integer T, template <typename> class Set>
class CIr77Z {
   public:
    using value_type = T;
    using set_type = Set<T>;

    static constexpr T Least = set_type::Least;
    static constexpr T Greatest = set_type::Greatest;

   public:
    constexpr CIr77Z() = default;

    template <assert_standard_int V>
    constexpr CIr77Z(V const& x) : Data{Checked(x)} {}

    constexpr CIr77Z(CIr77Z const& x) = default;

    constexpr CIr77Z& operator=(CIr77Z const& x) = default;

    template <assert_standard_int V>
    constexpr CIr77Z& operator=(V const& x) {
        Data = Checked(x);
        return *this;
    }

    // the raw value
    constexpr T operator()() const { return Data; }

    // byte i, counted from the most significant: [0] is the high byte on any machine
    constexpr unsigned char operator[](std::size_t const& i) const {
        if (i >= sizeof(T)) throw std::out_of_range{std::string{set_type::Name} + ": byte index out of range."};

        using U = std::make_unsigned_t<T>;
        return static_cast<unsigned char>(static_cast<U>(Data) >> ((sizeof(T) - 1 - i) * 8));
    }

    // ── increment and decrement ──────────────────────────────────

    constexpr CIr77Z& operator++() {
        if (Data == Greatest) throw std::overflow_error{std::string{set_type::Name} + " increment overflow."};
        ++Data;
        return *this;
    }

    constexpr CIr77Z operator++(int) {
        CIr77Z before{*this};
        ++*this;
        return before;
    }

    constexpr CIr77Z& operator--() {
        if (Data == Least) throw std::overflow_error{std::string{set_type::Name} + " decrement overflow."};
        --Data;
        return *this;
    }

    constexpr CIr77Z operator--(int) {
        CIr77Z before{*this};
        --*this;
        return before;
    }

    // ── arithmetic ───────────────────────────────────────────────

    constexpr CIr77Z operator+() const { return *this; }

    // signed sets only; throws when the negation leaves the set (-x of a ZNegative is positive)
    constexpr CIr77Z operator-() const
        requires std::is_signed_v<T>
    {
        if (Data == std::numeric_limits<T>::min()) throw std::overflow_error{std::string{set_type::Name} + " negation overflow."};
        return Result(static_cast<T>(-Data), "negation");
    }

    constexpr CIr77Z operator+(CIr77Z const& x) const {
        if (detail::AddOverflows(Data, x.Data)) throw std::overflow_error{std::string{set_type::Name} + " addition overflow."};
        return Result(static_cast<T>(Data + x.Data), "addition");
    }

    constexpr CIr77Z operator-(CIr77Z const& x) const {
        if (detail::SubOverflows(Data, x.Data)) throw std::overflow_error{std::string{set_type::Name} + " subtraction overflow."};
        return Result(static_cast<T>(Data - x.Data), "subtraction");
    }

    constexpr CIr77Z operator*(CIr77Z const& x) const {
        if (detail::MulOverflows(Data, x.Data)) throw std::overflow_error{std::string{set_type::Name} + " multiplication overflow."};
        return Result(static_cast<T>(Data * x.Data), "multiplication");
    }

    // integer division leaves Z, so the quotient is real
    CIr77PRECISION<double> operator/(CIr77Z const& x) const {
        if (x.Data == 0) throw std::runtime_error{std::string{set_type::Name} + " division by zero."};
        return CIr77PRECISION<double>{static_cast<double>(Data) / static_cast<double>(x.Data)};
    }

    // |this| mod |x|
    constexpr std::size_t operator%(CIr77Z const& x) const {
        if (x.Data == 0) throw std::runtime_error{std::string{set_type::Name} + " division by zero."};
        return static_cast<std::size_t>(detail::Magnitude(Data) % detail::Magnitude(x.Data));
    }

    // ── bitwise ──────────────────────────────────────────────────

    constexpr CIr77Z operator~() const { return Result(static_cast<T>(~Data), "complement"); }

    constexpr CIr77Z operator&(CIr77Z const& x) const { return Result(static_cast<T>(Data & x.Data), "and"); }

    constexpr CIr77Z operator|(CIr77Z const& x) const { return Result(static_cast<T>(Data | x.Data), "or"); }

    constexpr CIr77Z operator^(CIr77Z const& x) const { return Result(static_cast<T>(Data ^ x.Data), "xor"); }

    constexpr CIr77Z operator>>(CIr77Z const& x) const {
        std::size_t const shift = Shift(x.Data);
        return Result(static_cast<T>(Data >> shift), "right shift");
    }

    // throws when a set bit is shifted out
    constexpr CIr77Z operator<<(CIr77Z const& x) const {
        std::size_t const shift = Shift(x.Data);

        using U = std::make_unsigned_t<T>;
        U const bits = static_cast<U>(Data);
        U const shifted = static_cast<U>(bits << shift);

        if constexpr (std::is_signed_v<T>) {
            if (static_cast<T>(static_cast<T>(shifted) >> shift) != Data)
                throw std::overflow_error{std::string{set_type::Name} + " left shift overflow."};
        } else if (static_cast<U>(shifted >> shift) != bits) {
            throw std::overflow_error{std::string{set_type::Name} + " left shift overflow."};
        }

        return Result(static_cast<T>(shifted), "left shift");
    }

    // ── logic and comparison ─────────────────────────────────────

    constexpr bool operator!() const { return !Data; }

    constexpr bool operator&&(CIr77Z const& x) const { return Data && x.Data; }

    constexpr bool operator||(CIr77Z const& x) const { return Data || x.Data; }

    constexpr bool operator==(CIr77Z const& x) const = default;

    constexpr std::strong_ordering operator<=>(CIr77Z const& x) const = default;

    // ── compound assignment ──────────────────────────────────────

    constexpr CIr77Z& operator+=(CIr77Z const& x) { return *this = *this + x; }

    constexpr CIr77Z& operator-=(CIr77Z const& x) { return *this = *this - x; }

    constexpr CIr77Z& operator*=(CIr77Z const& x) { return *this = *this * x; }

    // a quotient isn't a member of Z, and a remainder is a size
    CIr77Z& operator/=(CIr77Z const&) = delete;

    CIr77Z& operator%=(CIr77Z const&) = delete;

    constexpr CIr77Z& operator&=(CIr77Z const& x) { return *this = *this & x; }

    constexpr CIr77Z& operator|=(CIr77Z const& x) { return *this = *this | x; }

    constexpr CIr77Z& operator^=(CIr77Z const& x) { return *this = *this ^ x; }

    constexpr CIr77Z& operator>>=(CIr77Z const& x) { return *this = *this >> x; }

    constexpr CIr77Z& operator<<=(CIr77Z const& x) { return *this = *this << x; }

    // ── sign (signed sets) ───────────────────────────────────────

    // true when negative
    constexpr bool Sign() const
        requires std::is_signed_v<T>
    {
        return Data < 0;
    }

    // sets or clears the sign bit, as raw bits; throws when that leaves the set
    constexpr void Sign(bool const& set)
        requires std::is_signed_v<T>
    {
        using U = std::make_unsigned_t<T>;
        constexpr U top = U{1} << (sizeof(T) * 8 - 1);
        U bits = static_cast<U>(Data);
        bits = set ? static_cast<U>(bits | top) : static_cast<U>(bits & static_cast<U>(~top));
        Data = Checked(static_cast<T>(bits));
    }

   private:
    template <assert_standard_int V>
    static constexpr T Checked(V const& x) {
        if (!std::in_range<T>(x) || static_cast<T>(x) < Least || static_cast<T>(x) > Greatest)
            throw std::domain_error{std::string{set_type::Name} + ": value is not in the set."};
        return static_cast<T>(x);
    }

    static constexpr CIr77Z Result(T const& x, char const* what) {
        if (x < Least || x > Greatest) throw std::overflow_error{std::string{set_type::Name} + " " + what + " leaves the set."};
        return CIr77Z{x};
    }

    static constexpr std::size_t Shift(T const& x) {
        if (x < 0 || static_cast<std::size_t>(x) >= sizeof(T) * 8)
            throw std::out_of_range{std::string{set_type::Name} + ": shift count out of range."};
        return static_cast<std::size_t>(x);
    }

   private:
    T Data{set_type::Default};
};

template <assert_signed_int T>
using CIr77ZINTEGER = CIr77Z<T, CIr77SetZInteger>;

template <assert_signed_int T>
using CIr77ZNEGATIVE = CIr77Z<T, CIr77SetZNegative>;

template <assert_signed_int T>
using CIr77ZNONPOS = CIr77Z<T, CIr77SetZNonPos>;

template <assert_unsigned_int T>
using CIr77ZNONNEG = CIr77Z<T, CIr77SetZNonNeg>;

template <assert_unsigned_int T>
using CIr77ZPOSITIVE = CIr77Z<T, CIr77SetZPositive>;

using CIr77INTEGER8 = CIr77ZINTEGER<std::int8_t>;
using CIr77INTEGER16 = CIr77ZINTEGER<std::int16_t>;
using CIr77INTEGER32 = CIr77ZINTEGER<std::int32_t>;
using CIr77INTEGER64 = CIr77ZINTEGER<std::int64_t>;

using ZNeg8 = CIr77ZNEGATIVE<std::int8_t>;
using ZNeg16 = CIr77ZNEGATIVE<std::int16_t>;
using ZNeg32 = CIr77ZNEGATIVE<std::int32_t>;
using ZNeg64 = CIr77ZNEGATIVE<std::int64_t>;

namespace detail {
template <typename T, template <typename> class Set>
struct IsZOf : std::false_type {};

template <typename V, template <typename> class Set>
struct IsZOf<CIr77Z<V, Set>, Set> : std::true_type {};
}  // namespace detail

template <typename T>
concept ASSERT_CIr77ZINTEGER = detail::IsZOf<T, CIr77SetZInteger>::value;

template <typename T>
concept ASSERT_CIr77ZNEGATIVE = detail::IsZOf<T, CIr77SetZNegative>::value;

template <typename T>
concept ASSERT_CIr77ZNONPOS = detail::IsZOf<T, CIr77SetZNonPos>::value;

template <typename T>
concept ASSERT_CIr77ZNONNEG = detail::IsZOf<T, CIr77SetZNonNeg>::value;

template <typename T>
concept ASSERT_CIr77ZPOSITIVE = detail::IsZOf<T, CIr77SetZPositive>::value;

template <typename T>
concept ASSERT_CIr77Z = ASSERT_CIr77ZINTEGER<T> || ASSERT_CIr77ZNEGATIVE<T> || ASSERT_CIr77ZNONPOS<T> || ASSERT_CIr77ZNONNEG<T> ||
                        ASSERT_CIr77ZPOSITIVE<T>;

}  // namespace CIr77TENSOR

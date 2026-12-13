#pragma once

// CIr77Buffer -- a sizeable byte buffer, with bitwise operations across the whole buffer.
// Header-only, standard C++20. Part of Ir77Tensor.
//
//   CIr77BUFFER        a run of bytes that can grow and shrink; byte 0 is the first
//
// Errors throw: std::out_of_range for an index or a range, std::invalid_argument for buffers of different sizes.

#include <cstddef>
#include <cstring>
#include <iterator>
#include <stdexcept>
#include <type_traits>
#include <vector>

namespace CIr77TENSOR {

// a shift moves bits across the whole buffer as one big-endian number
class CIr77BUFFER {
   public:
    using iterator = std::vector<unsigned char>::iterator;
    using const_iterator = std::vector<unsigned char>::const_iterator;

   public:
    CIr77BUFFER() = default;

    // size zero bytes
    explicit CIr77BUFFER(std::size_t const& size) : Data(size, 0) {}

    // the bytes in [begin, end)
    template <std::input_iterator It>
    CIr77BUFFER(It begin, It end) : Data(begin, end) {}

    // the bytes of any trivially copyable value, in memory order: an integer, a float, a struct
    template <typename V>
        requires(std::is_trivially_copyable_v<V> && !std::is_pointer_v<V>)
    static CIr77BUFFER From(V const& x) {
        CIr77BUFFER A(sizeof(V));
        std::memcpy(A.Data.data(), &x, sizeof(V));
        return A;
    }

   public:
    unsigned char* operator()() { return Data.data(); }

    unsigned char const* operator()() const { return Data.data(); }

    unsigned char& operator[](std::size_t const& i) {
        if (i >= Data.size()) throw std::out_of_range{"Buffer index out of range."};
        return Data[i];
    }

    unsigned char const& operator[](std::size_t const& i) const {
        if (i >= Data.size()) throw std::out_of_range{"Buffer index out of range."};
        return Data[i];
    }

    iterator begin() { return Data.begin(); }
    iterator end() { return Data.end(); }
    const_iterator begin() const { return Data.begin(); }
    const_iterator end() const { return Data.end(); }

    // ── size ─────────────────────────────────────────────────────

    std::size_t Size() const { return Data.size(); }

    bool Empty() const { return Data.empty(); }

    // grows with zeros at the end, or drops bytes off the end
    void Resize(std::size_t const& size) { Data.resize(size, 0); }

    void Reserve(std::size_t const& size) { Data.reserve(size); }

    void Clear() { Data.clear(); }

    // ── editing ──────────────────────────────────────────────────

    void PushBack(unsigned char const& byte) { Data.push_back(byte); }

    void Append(CIr77BUFFER const& x) { Data.insert(Data.end(), x.Data.begin(), x.Data.end()); }

    // x's bytes, inserted before byte pos; pos == Size() appends
    void Insert(std::size_t const& pos, CIr77BUFFER const& x) {
        if (pos > Data.size()) throw std::out_of_range{"Buffer index out of range."};
        Data.insert(Data.begin() + static_cast<std::ptrdiff_t>(pos), x.Data.begin(), x.Data.end());
    }

    // removes the bytes in [beg, end)
    void Erase(std::size_t const& beg, std::size_t const& end) {
        if (beg >= end || end > Data.size()) throw std::out_of_range{"Buffer: invalid range."};
        Data.erase(Data.begin() + static_cast<std::ptrdiff_t>(beg), Data.begin() + static_cast<std::ptrdiff_t>(end));
    }

    // the bytes in [beg, end) as a new buffer
    CIr77BUFFER Slice(std::size_t const& beg, std::size_t const& end) const {
        if (beg > end || end > Data.size()) throw std::out_of_range{"Buffer: invalid range."};
        return CIr77BUFFER(Data.begin() + static_cast<std::ptrdiff_t>(beg), Data.begin() + static_cast<std::ptrdiff_t>(end));
    }

    // ── no arithmetic on raw bytes ───────────────────────────────

    CIr77BUFFER& operator++() = delete;
    CIr77BUFFER& operator--() = delete;
    CIr77BUFFER operator+() const = delete;
    CIr77BUFFER operator-() const = delete;
    CIr77BUFFER operator+(CIr77BUFFER const&) const = delete;
    CIr77BUFFER operator-(CIr77BUFFER const&) const = delete;
    CIr77BUFFER operator*(CIr77BUFFER const&) const = delete;
    CIr77BUFFER operator/(CIr77BUFFER const&) const = delete;
    CIr77BUFFER operator%(CIr77BUFFER const&) const = delete;
    bool operator&&(CIr77BUFFER const&) const = delete;
    bool operator||(CIr77BUFFER const&) const = delete;
    bool operator<(CIr77BUFFER const&) const = delete;
    bool operator>(CIr77BUFFER const&) const = delete;
    bool operator<=(CIr77BUFFER const&) const = delete;
    bool operator>=(CIr77BUFFER const&) const = delete;
    CIr77BUFFER& operator+=(CIr77BUFFER const&) = delete;
    CIr77BUFFER& operator-=(CIr77BUFFER const&) = delete;
    CIr77BUFFER& operator*=(CIr77BUFFER const&) = delete;
    CIr77BUFFER& operator/=(CIr77BUFFER const&) = delete;
    CIr77BUFFER& operator%=(CIr77BUFFER const&) = delete;

    // ── bitwise; both buffers must be the same size ──────────────

    CIr77BUFFER operator~() const {
        CIr77BUFFER A{*this};
        for (auto& byte : A.Data) byte = static_cast<unsigned char>(~byte);
        return A;
    }

    CIr77BUFFER operator&(CIr77BUFFER const& x) const { return Combine(x, [](unsigned char a, unsigned char b) { return a & b; }); }

    CIr77BUFFER operator|(CIr77BUFFER const& x) const { return Combine(x, [](unsigned char a, unsigned char b) { return a | b; }); }

    CIr77BUFFER operator^(CIr77BUFFER const& x) const { return Combine(x, [](unsigned char a, unsigned char b) { return a ^ b; }); }

    // toward the last byte; zeros come in at byte 0; the size stays
    CIr77BUFFER operator>>(std::size_t const& shift) const {
        std::size_t const n = Data.size();
        CIr77BUFFER A(n);
        if (shift >= n * 8) return A;

        std::size_t const bytes = shift / 8, bits = shift % 8;

        for (std::size_t i = n; i-- > bytes;) {
            unsigned int v = static_cast<unsigned int>(Data[i - bytes]) >> bits;
            if (bits && i - bytes > 0) v |= static_cast<unsigned int>(Data[i - bytes - 1]) << (8 - bits);
            A.Data[i] = static_cast<unsigned char>(v);
        }
        return A;
    }

    // toward byte 0; zeros come in at the last byte; the size stays
    CIr77BUFFER operator<<(std::size_t const& shift) const {
        std::size_t const n = Data.size();
        CIr77BUFFER A(n);
        if (shift >= n * 8) return A;

        std::size_t const bytes = shift / 8, bits = shift % 8;

        for (std::size_t i = 0; i + bytes < n; ++i) {
            unsigned int v = static_cast<unsigned int>(Data[i + bytes]) << bits;
            if (bits && i + bytes + 1 < n) v |= static_cast<unsigned int>(Data[i + bytes + 1]) >> (8 - bits);
            A.Data[i] = static_cast<unsigned char>(v);
        }
        return A;
    }

    CIr77BUFFER& operator&=(CIr77BUFFER const& x) { return *this = *this & x; }
    CIr77BUFFER& operator|=(CIr77BUFFER const& x) { return *this = *this | x; }
    CIr77BUFFER& operator^=(CIr77BUFFER const& x) { return *this = *this ^ x; }
    CIr77BUFFER& operator>>=(std::size_t const& shift) { return *this = *this >> shift; }
    CIr77BUFFER& operator<<=(std::size_t const& shift) { return *this = *this << shift; }

    // ── tests ────────────────────────────────────────────────────

    // true when empty or every byte is zero
    bool operator!() const {
        for (auto byte : Data)
            if (byte != 0) return false;
        return true;
    }

    // the same size and the same bytes
    bool operator==(CIr77BUFFER const& x) const { return Data == x.Data; }

   private:
    template <typename F>
    CIr77BUFFER Combine(CIr77BUFFER const& x, F op) const {
        if (Data.size() != x.Data.size()) throw std::invalid_argument{"Buffer: buffers differ in size."};

        CIr77BUFFER A(Data.size());
        for (std::size_t i = 0; i < Data.size(); ++i) A.Data[i] = static_cast<unsigned char>(op(Data[i], x.Data[i]));
        return A;
    }

   private:
    std::vector<unsigned char> Data{};
};

}  // namespace CIr77TENSOR

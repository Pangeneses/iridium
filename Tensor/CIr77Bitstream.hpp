#pragma once

// CIr77Bitstream -- a growable stream of bits, with a read cursor.
// Header-only, standard C++20. Part of Ir77Tensor.
//
//   CIr77BITSTREAM     bits stored most significant first in each byte; push and pull values in a chosen bit and byte order
//
// Errors throw: std::out_of_range for an index or a range, std::invalid_argument for a bad count or mismatched lengths,
// std::runtime_error for an empty stream or an invalid cursor.

#include <cstddef>
#include <cstdint>
#include <deque>
#include <stdexcept>

#include "CIr77Buffer.hpp"
#include "CIr77Integer.hpp"

namespace CIr77TENSOR {

// ── CIr77BITSTREAM: a stream of bits ─────────────────────────────────────────────────────────────────────────────────────────────────────

// Bit i is in byte i / 8, the most significant bit of each byte first. The stream holds exactly BitStreamSize() bits;
// the unused tail of the last byte is always zero. The cursor (the sentinel) is a bit index, so it survives every edit.
class CIr77BITSTREAM {
   public:
    typedef enum BIT { BIT_ZERO = 0, BIT_ONE = 1 } BIT;

    // the order a value's bits go in: LEFT_RIGHT = most significant first
    typedef enum BIT_CONSUMPTION { BIT_CONSUMPTION_LEFT_RIGHT = 0, BIT_CONSUMPTION_RIGHT_LEFT = 1 } BIT_CONSUMPTION;

    // the order a value's bytes go in: LEFT_RIGHT = most significant first, on any machine
    typedef enum BYTE_CONSUMPTION { BYTE_CONSUMPTION_LEFT_RIGHT = 0, BYTE_CONSUMPTION_RIGHT_LEFT = 1 } BYTE_CONSUMPTION;

   public:
    CIr77BITSTREAM() = default;

    // every bit of a buffer
    explicit CIr77BITSTREAM(CIr77BUFFER const& buffer) : CIr77BITSTREAM(buffer.begin(), buffer.end()) {}

    // every bit of the bytes in [begin, end)
    template <typename It>
    CIr77BITSTREAM(It begin, It end) : Data(begin, end) {
        Bits = Data.size() * 8;
    }

   public:
    void SetBitConsumption(BIT_CONSUMPTION const& set) { BitConsume = set; }

    void SetByteConsumption(BYTE_CONSUMPTION const& set) { ByteConsume = set; }

    bool InRange(std::size_t const& i) const { return i < Bits; }

    // ── bits ─────────────────────────────────────────────────────

    // the bit at the cursor
    BIT operator()() const {
        if (!ValidSentinel()) throw std::runtime_error{"BitStream: invalid sentinel."};
        return Get(Sentinel);
    }

    void operator()(std::size_t const& i, BIT const& set) {
        if (!InRange(i)) throw std::out_of_range{"BitStream: index out of range."};
        Set(i, set);
    }

    BIT operator[](std::size_t const& i) const {
        if (!InRange(i)) throw std::out_of_range{"BitStream: index out of range."};
        return Get(i);
    }

    // ── the cursor ───────────────────────────────────────────────

    // moves forward one bit, then reads it
    BIT operator++() {
        Step(+1);
        return Get(Sentinel);
    }

    // reads the bit, then moves forward one
    BIT operator++(int) {
        if (!ValidSentinel()) throw std::runtime_error{"BitStream: invalid sentinel."};
        BIT const bit = Get(Sentinel);
        Step(+1);
        return bit;
    }

    // moves back one bit, then reads it
    BIT operator--() {
        Step(-1);
        return Get(Sentinel);
    }

    // reads the bit, then moves back one
    BIT operator--(int) {
        if (!ValidSentinel()) throw std::runtime_error{"BitStream: invalid sentinel."};
        BIT const bit = Get(Sentinel);
        Step(-1);
        return bit;
    }

    void BeginningOfStream() {
        if (Bits == 0) throw std::runtime_error{"BitStream: empty stream."};
        Sentinel = 0;
        isValidSentinel = true;
    }

    void EndOfStream() {
        if (Bits == 0) throw std::runtime_error{"BitStream: empty stream."};
        Sentinel = Bits - 1;
        isValidSentinel = true;
    }

    std::size_t ForwardSentinelPosition() const {
        if (!ValidSentinel()) throw std::runtime_error{"BitStream: invalid sentinel."};
        return Sentinel;
    }

    // the cursor counted from the end: 0 is the last bit
    std::size_t ReverseSentinelPosition() const {
        if (!ValidSentinel()) throw std::runtime_error{"BitStream: invalid sentinel."};
        return Bits - 1 - Sentinel;
    }

    // bits from the cursor to the end, the cursor's own included
    std::size_t Remain() const {
        if (!ValidSentinel()) throw std::runtime_error{"BitStream: invalid sentinel."};
        return Bits - Sentinel;
    }

    // the first match at or after the cursor; on a match the cursor moves to its first bit
    bool FindNextOf(CIr77BITSTREAM const& find) {
        if (find.Bits == 0) throw std::invalid_argument{"BitStream: nothing to find."};
        if (find.Bits > Bits) return false;

        std::size_t const from = ValidSentinel() ? Sentinel : 0;

        for (std::size_t i = from; i + find.Bits <= Bits; ++i)
            if (Matches(i, find)) {
                Sentinel = i;
                isValidSentinel = true;
                return true;
            }
        return false;
    }

    // the last match starting at or before the cursor; on a match the cursor moves to its first bit
    bool ReverseFindNextOf(CIr77BITSTREAM const& find) {
        if (find.Bits == 0) throw std::invalid_argument{"BitStream: nothing to find."};
        if (find.Bits > Bits) return false;

        std::size_t const last = Bits - find.Bits;
        std::size_t i = ValidSentinel() && Sentinel < last ? Sentinel : last;

        for (;; --i) {
            if (Matches(i, find)) {
                Sentinel = i;
                isValidSentinel = true;
                return true;
            }
            if (i == 0) break;
        }
        return false;
    }

    // ── bitwise, bit for bit; both streams must be the same length ──

    CIr77BITSTREAM operator~() const {
        CIr77BITSTREAM A{*this};
        for (auto& byte : A.Data) byte = static_cast<unsigned char>(~byte);
        A.ClearTail();
        return A;
    }

    CIr77BITSTREAM operator&(CIr77BITSTREAM const& x) const { return Combine(x, [](unsigned char a, unsigned char b) { return a & b; }); }

    CIr77BITSTREAM operator|(CIr77BITSTREAM const& x) const { return Combine(x, [](unsigned char a, unsigned char b) { return a | b; }); }

    CIr77BITSTREAM operator^(CIr77BITSTREAM const& x) const { return Combine(x, [](unsigned char a, unsigned char b) { return a ^ b; }); }

    CIr77BITSTREAM& operator&=(CIr77BITSTREAM const& x) { return *this = *this & x; }

    CIr77BITSTREAM& operator|=(CIr77BITSTREAM const& x) { return *this = *this | x; }

    CIr77BITSTREAM& operator^=(CIr77BITSTREAM const& x) { return *this = *this ^ x; }

    // the length stays: zeros come in at the front, bits fall off the end
    CIr77BITSTREAM& operator>>=(std::size_t const& shift) {
        if (shift >= Bits) {
            for (auto& byte : Data) byte = 0;
            return *this;
        }
        for (std::size_t i = Bits; i-- > shift;) Set(i, Get(i - shift));
        for (std::size_t i = 0; i < shift; ++i) Set(i, BIT_ZERO);
        return *this;
    }

    // the length stays: bits fall off the front, zeros come in at the end
    CIr77BITSTREAM& operator<<=(std::size_t const& shift) {
        if (shift >= Bits) {
            for (auto& byte : Data) byte = 0;
            return *this;
        }
        for (std::size_t i = 0; i + shift < Bits; ++i) Set(i, Get(i + shift));
        for (std::size_t i = Bits - shift; i < Bits; ++i) Set(i, BIT_ZERO);
        return *this;
    }

    // ── tests ────────────────────────────────────────────────────

    // true when empty or every bit is zero
    bool operator!() const {
        for (auto byte : Data)
            if (byte != 0) return false;
        return true;
    }

    // the same length and the same bits; the cursors don't count
    bool operator==(CIr77BITSTREAM const& x) const { return Bits == x.Bits && Data == x.Data; }

    // ── adding ───────────────────────────────────────────────────

    // the low `bits` bits of data, in the bit order
    template <assert_unsigned_int U>
    void PushBits(U const& data, std::size_t const& bits = sizeof(U) * 8) {
        if (bits < 1 || bits > sizeof(U) * 8) throw std::invalid_argument{"BitStream: invalid bit count in PushBits."};

        if (BitConsume == BIT_CONSUMPTION_LEFT_RIGHT)
            for (std::size_t i = bits; i-- > 0;) Push(((data >> i) & U{1}) ? BIT_ONE : BIT_ZERO);
        else
            for (std::size_t i = 0; i < bits; ++i) Push(((data >> i) & U{1}) ? BIT_ONE : BIT_ZERO);
    }

    // every byte of data, in the byte order, each in the bit order
    template <assert_unsigned_int U>
    void PushBytes(U const& data) {
        constexpr std::size_t count = sizeof(U);

        for (std::size_t k = 0; k < count; ++k) {
            std::size_t const byte = ByteConsume == BYTE_CONSUMPTION_LEFT_RIGHT ? count - 1 - k : k;
            PushBits(static_cast<std::uint8_t>(data >> (byte * 8)), 8);
        }
    }

    // ── reading ──────────────────────────────────────────────────

    // `bits` bits from the cursor, in the bit order; the cursor moves past them
    template <assert_unsigned_int U>
    U PullBits(std::size_t const& bits = sizeof(U) * 8) {
        if (bits < 1 || bits > sizeof(U) * 8) throw std::invalid_argument{"BitStream: invalid bit count in PullBits."};
        if (!ValidSentinel()) throw std::runtime_error{"BitStream: invalid sentinel."};
        if (bits > Bits - Sentinel) throw std::out_of_range{"BitStream: not enough bits to pull."};

        U value{0};
        for (std::size_t i = 0; i < bits; ++i)
            if (Get(Sentinel + i) == BIT_ONE) {
                std::size_t const at = BitConsume == BIT_CONSUMPTION_LEFT_RIGHT ? bits - 1 - i : i;
                value = static_cast<U>(value | static_cast<U>(U{1} << at));
            }

        Sentinel += bits;
        return value;
    }

    // every byte of a U from the cursor, in the byte order, each in the bit order; the cursor moves past them
    template <assert_unsigned_int U>
    U PullBytes() {
        constexpr std::size_t count = sizeof(U);
        if (!ValidSentinel()) throw std::runtime_error{"BitStream: invalid sentinel."};
        if (count * 8 > Bits - Sentinel) throw std::out_of_range{"BitStream: not enough bits to pull."};

        U value{0};
        for (std::size_t k = 0; k < count; ++k) {
            std::size_t const byte = ByteConsume == BYTE_CONSUMPTION_LEFT_RIGHT ? count - 1 - k : k;
            value = static_cast<U>(value | static_cast<U>(static_cast<U>(PullBits<std::uint8_t>(8)) << (byte * 8)));
        }
        return value;
    }

    // ── inserting ────────────────────────────────────────────────

    // the first nbits bits of stream (most significant first), inserted before bit pos; pos == BitStreamSize() appends
    void InsertBits(std::size_t const& pos, std::deque<unsigned char> const& stream, std::size_t const& nbits) {
        if (pos > Bits) throw std::out_of_range{"BitStream: index out of range."};
        if (nbits > stream.size() * 8) throw std::out_of_range{"BitStream: more bits asked for than the data holds."};
        if (nbits == 0) return;

        std::size_t const old = Bits;
        Resize(Bits + nbits);

        for (std::size_t i = old; i-- > pos;) Set(i + nbits, Get(i));

        for (std::size_t i = 0; i < nbits; ++i) Set(pos + i, (stream[i / 8] & (0x80u >> (i % 8))) ? BIT_ONE : BIT_ZERO);

        isValidSentinel = false;
    }

    // ── removing ─────────────────────────────────────────────────

    void PopFrontBits(std::size_t const& num) {
        if (num < 1 || num > Bits) throw std::out_of_range{"BitStream: invalid number of bits to remove."};
        BitErase(0, num);
    }

    void PopFrontBytes(std::size_t const& num) {
        if (num < 1 || num * 8 > Bits) throw std::out_of_range{"BitStream: invalid number of bytes to remove."};
        Data.erase(Data.begin(), Data.begin() + static_cast<std::ptrdiff_t>(num));
        Bits -= num * 8;
        isValidSentinel = false;
    }

    void PopBackBits(std::size_t const& num) {
        if (num < 1 || num > Bits) throw std::out_of_range{"BitStream: invalid number of bits to remove."};
        Resize(Bits - num);
        isValidSentinel = false;
    }

    void PopBackBytes(std::size_t const& num) {
        if (num < 1 || num * 8 > Bits) throw std::out_of_range{"BitStream: invalid number of bytes to remove."};
        PopBackBits(num * 8);
    }

    // removes the bits in [beg, end)
    void BitErase(std::size_t const& beg, std::size_t const& end) {
        if (beg >= end || end > Bits) throw std::out_of_range{"BitStream: invalid range."};

        std::size_t const count = end - beg;
        for (std::size_t i = end; i < Bits; ++i) Set(i - count, Get(i));

        Resize(Bits - count);
        isValidSentinel = false;
    }

    void ClearStream() {
        Data.clear();
        Bits = 0;
        Sentinel = 0;
        isValidSentinel = false;
        BitConsume = BIT_CONSUMPTION_LEFT_RIGHT;
        ByteConsume = BYTE_CONSUMPTION_LEFT_RIGHT;
    }

    // ── size and data ────────────────────────────────────────────

    std::size_t BitStreamSize() const { return Bits; }

    // pads with zeros to the next byte boundary
    void ByteAlignPadEnd() { Resize((Bits + 7) / 8 * 8); }

    // a copy of the bytes; the last byte's unused bits are zero
    std::deque<unsigned char> GetDataView() const { return Data; }

    // the bytes as a buffer; the last byte's unused bits are zero
    CIr77BUFFER ToBuffer() const { return CIr77BUFFER(Data.begin(), Data.end()); }

   private:
    // no arithmetic or ordering on a stream
    CIr77BITSTREAM operator+() const = delete;
    CIr77BITSTREAM operator-() const = delete;
    CIr77BITSTREAM operator+(CIr77BITSTREAM const&) const = delete;
    CIr77BITSTREAM operator-(CIr77BITSTREAM const&) const = delete;
    CIr77BITSTREAM operator*(CIr77BITSTREAM const&) const = delete;
    CIr77BITSTREAM operator/(CIr77BITSTREAM const&) const = delete;
    CIr77BITSTREAM operator%(CIr77BITSTREAM const&) const = delete;
    bool operator&&(CIr77BITSTREAM const&) const = delete;
    bool operator||(CIr77BITSTREAM const&) const = delete;
    bool operator<(CIr77BITSTREAM const&) const = delete;
    bool operator>(CIr77BITSTREAM const&) const = delete;
    bool operator<=(CIr77BITSTREAM const&) const = delete;
    bool operator>=(CIr77BITSTREAM const&) const = delete;

    bool ValidSentinel() const { return isValidSentinel && Sentinel < Bits; }

    BIT Get(std::size_t const& i) const { return (Data[i / 8] & (0x80u >> (i % 8))) ? BIT_ONE : BIT_ZERO; }

    void Set(std::size_t const& i, BIT const& bit) {
        unsigned char const mask = static_cast<unsigned char>(0x80u >> (i % 8));
        Data[i / 8] = bit == BIT_ONE ? static_cast<unsigned char>(Data[i / 8] | mask) : static_cast<unsigned char>(Data[i / 8] & ~mask);
    }

    void Push(BIT const& bit) {
        Resize(Bits + 1);
        Set(Bits - 1, bit);
    }

    // grows with zeros, or shrinks and clears the dropped bits
    void Resize(std::size_t const& bits) {
        Data.resize((bits + 7) / 8, 0);
        Bits = bits;
        ClearTail();
    }

    void ClearTail() {
        if (Bits % 8 && !Data.empty()) Data.back() = static_cast<unsigned char>(Data.back() & (0xFFu << (8 - Bits % 8)));
    }

    void Step(int direction) {
        if (!ValidSentinel()) throw std::runtime_error{"BitStream: invalid sentinel."};

        if (direction > 0) {
            if (Sentinel + 1 >= Bits) throw std::out_of_range{"BitStream: end of stream."};
            ++Sentinel;
        } else {
            if (Sentinel == 0) throw std::out_of_range{"BitStream: beginning of stream."};
            --Sentinel;
        }
    }

    bool Matches(std::size_t const& at, CIr77BITSTREAM const& find) const {
        for (std::size_t j = 0; j < find.Bits; ++j)
            if (Get(at + j) != find.Get(j)) return false;
        return true;
    }

    template <typename F>
    CIr77BITSTREAM Combine(CIr77BITSTREAM const& x, F op) const {
        if (Bits != x.Bits) throw std::invalid_argument{"BitStream: streams differ in length."};

        CIr77BITSTREAM A{*this};
        for (std::size_t i = 0; i < A.Data.size(); ++i) A.Data[i] = static_cast<unsigned char>(op(Data[i], x.Data[i]));
        A.ClearTail();
        return A;
    }

   private:
    BIT_CONSUMPTION BitConsume{BIT_CONSUMPTION_LEFT_RIGHT};

    BYTE_CONSUMPTION ByteConsume{BYTE_CONSUMPTION_LEFT_RIGHT};

    std::deque<unsigned char> Data{};

    std::size_t Bits{0};

    std::size_t Sentinel{0};

    bool isValidSentinel{false};
};

}  // namespace CIr77TENSOR

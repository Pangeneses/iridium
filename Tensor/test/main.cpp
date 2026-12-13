#include "../CIr77Arithmetic.hpp"
#include "../CIr77Bitstream.hpp"
#include "../CIr77Buffer.hpp"
#include "../CIr77Integer.hpp"
#include <cassert>
#include <iostream>
using namespace CIr77TENSOR;

template <class F> bool Throws(F f) { try { f(); } catch (std::exception const&) { return true; } return false; }

int main() {
    // integers
    CIr77INTEGER8 a{100}, b{27};
    assert((a + b)() == 127);
    assert(Throws([&] { auto c = a + CIr77INTEGER8{28}; (void)c; }));
    assert(Throws([&] { CIr77INTEGER8 m{-128}; auto c = -m; (void)c; }));
    assert((CIr77INTEGER64{std::numeric_limits<int64_t>::min()} - CIr77INTEGER64{0})() == std::numeric_limits<int64_t>::min());
    assert(Throws([] { auto c = CIr77INTEGER64{std::numeric_limits<int64_t>::min()} - CIr77INTEGER64{1}; (void)c; }));
    assert(Throws([] { auto c = CIr77INTEGER32{65536} * CIr77INTEGER32{32768}; (void)c; }));
    assert((CIr77INTEGER32{-46340} * CIr77INTEGER32{46340})() == -46340 * 46340);
    assert((CIr77INTEGER16{-7} % CIr77INTEGER16{3}) == 1);
    assert((CIr77INTEGER16{7} / CIr77INTEGER16{2})() == 3.5);

    ZNeg8 n{};
    assert(n() == -1);
    assert(Throws([] { ZNeg8 x{0}; (void)x; }));
    assert(Throws([&] { ++n; }));
    assert(Throws([&] { auto c = -n; (void)c; }));
    assert((n + ZNeg8{-5})() == -6);

    CIr77ZPOSITIVE<uint16_t> p{};
    assert(p() == 1);
    assert(Throws([&] { --p; }));
    assert(Throws([] { auto c = CIr77ZPOSITIVE<uint8_t>{3} - CIr77ZPOSITIVE<uint8_t>{3}; (void)c; }));
    assert(Throws([] { auto c = CIr77ZNONNEG<uint8_t>{3} - CIr77ZNONNEG<uint8_t>{4}; (void)c; }));
    assert((CIr77ZNONNEG<uint8_t>{3} - CIr77ZNONNEG<uint8_t>{3})() == 0);
    assert(Throws([] { auto c = CIr77ZNONNEG<uint8_t>{0x81} << CIr77ZNONNEG<uint8_t>{1}; (void)c; }));
    assert((CIr77ZNONNEG<uint8_t>{0x41} << CIr77ZNONNEG<uint8_t>{1})() == 0x82);
    assert(Throws([] { auto c = CIr77ZNONPOS<int8_t>{-1} * CIr77ZNONPOS<int8_t>{-1}; (void)c; }));

    CIr77INTEGER32 bytes{0x11223344};
    assert(bytes[0] == 0x11 && bytes[3] == 0x44);
    assert(Throws([&] { (void)bytes[4]; }));
    assert(CIr77INTEGER8{-3} < CIr77INTEGER8{2});
    CIr77INTEGER8 s{5}; s.Sign(true); assert(s() == static_cast<int8_t>(0x85) && s.Sign());

    static_assert(ASSERT_CIr77ZPOSITIVE<CIr77ZPOSITIVE<uint64_t>>);
    static_assert(!ASSERT_CIr77ZPOSITIVE<CIr77ZNONNEG<uint64_t>>);

    // arithmetic
    assert(ZPositivePower(CIr77ZPOSITIVE<uint64_t>{3}, CIr77ZPOSITIVE<uint64_t>{4})() == 81);
    assert(Throws([] { ZPositivePower(CIr77ZPOSITIVE<uint8_t>{2}, CIr77ZPOSITIVE<uint8_t>{8}); }));
    assert(ZPositiveCyclic(CIr77ZPOSITIVE<uint64_t>{12}, CIr77ZPOSITIVE<uint64_t>{4}).value()() == 3);
    assert(!ZPositiveCyclic(CIr77ZPOSITIVE<uint64_t>{13}, CIr77ZPOSITIVE<uint64_t>{4}));

    // mantissa
    CIr77MANTISSA<double> m{-6.5};
    assert(m.Sign() && m.Exponent() == 1025 && m() == -6.5);
    assert(m.IsNegative() && !m.IsInteger() && m.IsReal());
    CIr77MANTISSA<float> f{1.0f};
    assert(f.Exponent() == 127 && f.Mantissa() == 0);
    CIr77MANTISSA<double> rebuilt{false, m.Mantissa(), m.Exponent()};
    assert(rebuilt() == 6.5);
    assert(Throws([] { CIr77MANTISSA<float> x{}; x.Exponent(255); x.Mantissa(1u << 23); }));
    CIr77MANTISSA<long double> ld{-3.25L};
    assert(ld() == -3.25L && ld.Sign() && ld.Floor() == -4.0L);
    assert(CIr77MANTISSA<double>{std::numeric_limits<double>::max()}.IsMaximum());

    // precision
    CIr77PRECISION<double> x{1.5}, y{2.0};
    assert((x * y)() == 3.0 && (x / y)() == 0.75 && (CIr77PRECISION<double>{7.5} % y)() == 1.5);
    assert(Throws([] { auto c = CIr77PRECISION<float>{3e38f} * CIr77PRECISION<float>{10.f}; (void)c; }));
    assert(Throws([&] { auto c = x / CIr77PRECISION<double>{0.0}; (void)c; }));
    x += y; assert(x() == 3.5); ++x; assert(x() == 4.5);
    assert(CIr77PRECISION<double>{-2.0}.Abs()() == 2.0 && x > y);

    // buffer
    CIr77BUFFER fb = CIr77BUFFER::From(std::uint32_t{0});
    assert(fb.Size() == 4);
    fb[0] = 0x80; fb[3] = 0x01;
    auto r = fb >> 1;
    assert(r[0] == 0x40 && r[3] == 0x00 && r[2] == 0x00);
    auto l = fb << 9;
    assert(l[0] == 0x00 && l[1] == 0x00 && l[2] == 0x02 && l[3] == 0x00);
    auto l2 = fb << 1; assert(l2[0] == 0x00 && l2[3] == 0x02);
    assert(!(fb ^ fb) && (fb & ~fb) == CIr77BUFFER(4));
    assert(Throws([&] { auto c = fb & CIr77BUFFER(3); (void)c; }));
    fb.Resize(6); assert(fb.Size() == 6 && fb[5] == 0 && fb[0] == 0x80);
    fb.Append(CIr77BUFFER::From(std::uint8_t{0x7F})); assert(fb.Size() == 7 && fb[6] == 0x7F);
    fb.Insert(0, CIr77BUFFER(2)); assert(fb.Size() == 9 && fb[2] == 0x80);
    fb.Erase(0, 2); assert(fb.Size() == 7 && fb[0] == 0x80);
    auto sl = fb.Slice(3, 7); assert(sl.Size() == 4 && sl[0] == 0x01 && sl[3] == 0x7F);
    assert(Throws([&] { fb[7]; }));
    fb.Clear(); assert(fb.Empty() && !fb);

    // buffer <-> bit stream
    {
        CIr77BUFFER in = CIr77BUFFER::From(std::uint16_t{0});
        in[0] = 0xA5; in[1] = 0x3C;
        CIr77BITSTREAM s{in};
        assert(s.BitStreamSize() == 16);
        s.BeginningOfStream();
        assert(s.PullBits<std::uint8_t>(4) == 0xA && s.PullBits<std::uint16_t>(12) == 0x53C);
        s.PushBits(std::uint8_t{0b101}, 3);
        CIr77BUFFER out = s.ToBuffer();
        assert(out.Size() == 3 && out[0] == 0xA5 && out[1] == 0x3C && out[2] == 0xA0);
    }

    // bit stream
    CIr77BITSTREAM bs;
    bs.PushBits(std::uint8_t{0b101}, 3);
    bs.PushBytes(std::uint16_t{0xABCD});
    assert(bs.BitStreamSize() == 19);
    assert(bs[0] == CIr77BITSTREAM::BIT_ONE && bs[1] == CIr77BITSTREAM::BIT_ZERO && bs[2] == CIr77BITSTREAM::BIT_ONE);
    auto view = bs.GetDataView();
    assert(view[0] == 0b10110101 && view[1] == 0b01111001 && view[2] == 0b10100000);
    bs.BeginningOfStream();
    assert(bs++ == CIr77BITSTREAM::BIT_ONE && bs() == CIr77BITSTREAM::BIT_ZERO && ++bs == CIr77BITSTREAM::BIT_ONE);
    assert(bs.Remain() == 17 && bs.ReverseSentinelPosition() == 16);
    CIr77BITSTREAM find; find.PushBits(std::uint8_t{0xCD}, 8);
    assert(bs.FindNextOf(find) && bs.ForwardSentinelPosition() == 11);
    bs.PopFrontBits(3);
    assert(bs.BitStreamSize() == 16 && bs.GetDataView()[0] == 0xAB && bs.GetDataView()[1] == 0xCD);
    bs.BitErase(4, 12);
    assert(bs.BitStreamSize() == 8 && bs.GetDataView()[0] == 0xAD);
    bs.InsertBits(4, std::deque<unsigned char>{0xF0}, 4);
    assert(bs.BitStreamSize() == 12 && bs.GetDataView()[0] == 0xAF && bs.GetDataView()[1] == 0xD0);
    bs.PopBackBits(4); assert(bs.GetDataView().size() == 1 && bs.GetDataView()[0] == 0xAF);
    bs <<= 4; assert(bs.GetDataView()[0] == 0xF0);
    bs >>= 2; assert(bs.GetDataView()[0] == 0x3C);
    CIr77BITSTREAM other = ~bs; assert(other.GetDataView()[0] == 0xC3 && !(bs & other));
    bs.PushBits(std::uint8_t{1}, 1); bs.ByteAlignPadEnd(); assert(bs.BitStreamSize() == 16);
    bs.SetBitConsumption(CIr77BITSTREAM::BIT_CONSUMPTION_RIGHT_LEFT);
    bs.PushBits(std::uint8_t{0b001}, 3); assert(bs[16] == CIr77BITSTREAM::BIT_ONE && bs[18] == CIr77BITSTREAM::BIT_ZERO);
    bs.SetBitConsumption(CIr77BITSTREAM::BIT_CONSUMPTION_LEFT_RIGHT);
    bs.SetByteConsumption(CIr77BITSTREAM::BYTE_CONSUMPTION_RIGHT_LEFT);
    CIr77BITSTREAM le; le.SetByteConsumption(CIr77BITSTREAM::BYTE_CONSUMPTION_RIGHT_LEFT); le.PushBytes(std::uint16_t{0xABCD});
    assert(le.GetDataView()[0] == 0xCD && le.GetDataView()[1] == 0xAB);
    assert(Throws([] { CIr77BITSTREAM e; e.BeginningOfStream(); }));
    assert(Throws([&] { auto c = bs & le; (void)c; }));

    std::cout << "all passed\n";
}

#pragma once

#include "../interface/IIr77Enlisted.hpp"

namespace NSIr77RT {

typedef enum class Ir77VARType : unsigned int {
    Ir77Object,
    Ir77UUID = 1,
    Ir77Boolean = 2,
    Ir77Char = 3,
    Ir77WChar = 4,
    Ir77String = 5,
    Ir77WString = 6,
    Ir77UInt8 = 7,
    Ir77UInt16 = 8,
    Ir77UInt32 = 9,
    Ir77UInt64 = 10,
    Ir77Int16 = 11,
    Ir77Int32 = 12,
    Ir77Int64 = 13,
    Ir77F32 = 14,
    Ir77F64 = 15,
    Ir77F128 = 16,
    Ir77Data = 17,
    Ir77TimePoint = 18,
    Ir77System = 19,
    Ir77Tag = 20,
    Ir77TaggedObject = 21,
    Ir77TaggedEnlisted = 22,
    Ir77CollectObject = 23,
    Ir77CollectEnlisted = 24,
    Ir77RetVar = 25,
} Ir77VARType;

template <typename T>
struct IIr77VAR : virtual public IIr77Enlisted {
    IIr77VAR() = default;

    virtual void Set(T::type in) = 0;

    virtual T::type Get() const = 0;

    virtual Ir77VARType RAWType() const = 0;

    virtual ~IIr77VAR() = default;
};

template <typename T>
using PIr77VAR = IIr77VAR<T>*;

}  // namespace NSIr77RT
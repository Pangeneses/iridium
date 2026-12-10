#pragma once

#include <memory>
#include <vector>

#include "../interface/IIr77Enlisted.hpp"

#include "../types/Ir77Types.hpp"

namespace NSIr77RT {

struct IIr77Operand;
struct IIr77Stack;
struct IIr77Return;

typedef struct IIr77Patch : virtual public IIr77Enlisted {
    IIr77Patch() = default;

    virtual std::shared_ptr<IIr77Return const> AddOperation(Ir77Operator op, Ir77Execute execute) = 0;

    virtual std::shared_ptr<IIr77Return const> Operations(std::vector<Ir77Operator>& ops) const = 0;

    virtual std::shared_ptr<IIr77Return const> Forward(std::shared_ptr<IIr77Stack const>& stack) = 0;

    virtual ~IIr77Patch() = default;

}* PIr77Patch;
}  // namespace NSIr77RT

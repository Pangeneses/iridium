#pragma once

#include <cstdint>
#include <functional>
#include <map>
#include <memory>

#include "../interface/IIr77Enlisted.hpp"
#include "../interface/IIr77GUID.hpp"

#include "../types/Ir77Types.hpp"

namespace NSIr77RT {
struct IIr77Return;

typedef struct IIr77Operand : virtual public IIr77Enlisted {
    IIr77Operand() = default;

    virtual std::shared_ptr<IIr77Return const> IsEmpty() const = 0;

    virtual std::shared_ptr<IIr77Return const> SealOperand() = 0;

    virtual std::shared_ptr<IIr77Return const> IsSealed() const = 0;

    virtual std::shared_ptr<IIr77Return const> SetIndexed(std::uint64_t const& at, std::shared_ptr<IIr77Enlisted const>& obj) = 0;

    virtual std::shared_ptr<IIr77Return const> GetIndexed(std::uint64_t const& at, std::shared_ptr<IIr77Enlisted const>& obj) const = 0;

    virtual std::shared_ptr<IIr77Return const> Layout(Ir77Layout& layout) const = 0;

    // ── Claims ───────────────────────────────────────────────────
    // An operand belongs to one owner at a time. The thread running a stack claims every operand in it when the run
    // begins; until the run ends, every call from anyone else returns Ir77OperationConflict instead of racing.
    // A call from any other thread holds the operand for that call only.

    // dispatcher: from -> owner (from nullptr = unclaimed); Ir77OperationConflict if someone else holds it
    virtual std::shared_ptr<IIr77Return const> Claim(void const* owner, void const* from) const = 0;

    // dispatcher: owner -> unclaimed; does nothing if owner doesn't hold it
    virtual std::shared_ptr<IIr77Return const> Unclaim(void const* owner) const = 0;

    virtual ~IIr77Operand() = default;
}* PIr77Operand;
}  // namespace NSIr77RT
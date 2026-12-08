#pragma once

#include <cstddef>
#include <memory>

#include "../interface/IIr77Enlisted.hpp"
#include "../interface/IIr77Patch.hpp"

namespace NSIr77RT {

struct IIr77Operand;
struct IIr77Iterator;
struct IIr77Return;

// a stack's life, one way only: built, sealed, run (by a dispatcher -- locally or across REDOS), read back, released
//   Open      push
//   Sealed    iterate, dispatch
//   Running   nothing -- the dispatcher holds it, results aren't ready
//   Complete  read results
//   Failed    read results and the failure condition
//   Released  nothing -- delisted
enum class Ir77StackState { Open, Sealed, Running, Complete, Failed, Released };

typedef struct Ir77Operation {
    Ir77Operator op;
    std::shared_ptr<IIr77Operand> lhs;
    std::shared_ptr<IIr77Operand const> rhs;
    std::shared_ptr<IIr77Return const> ret;
} Ir77Operation;

typedef struct IIr77Stack : virtual public IIr77Enlisted {
    IIr77Stack() = default;

    virtual std::shared_ptr<IIr77Return const> IsEmpty() const = 0;

    virtual std::shared_ptr<IIr77Return const> PushOperation(Ir77Operation operation) = 0;

    virtual std::shared_ptr<IIr77Return const> SealStack() = 0;

    virtual std::shared_ptr<IIr77Return const> IsSealed() const = 0;

    virtual std::shared_ptr<IIr77Return const> ForwardIterator(std::shared_ptr<IIr77Iterator const>& itt) = 0;

    virtual std::shared_ptr<IIr77Return const> ReverseIterator(std::shared_ptr<IIr77Iterator const>& itt) = 0;

    // ── Lifecycle ────────────────────────────────────────────────
    virtual std::shared_ptr<IIr77Return const> State(Ir77StackState& state) const = 0;

    // dispatcher: Sealed -> Running
    virtual std::shared_ptr<IIr77Return const> BeginRun() = 0;

    // dispatcher: Running -> Complete, or -> Failed when condition isn't a success
    virtual std::shared_ptr<IIr77Return const> EndRun(std::shared_ptr<IIr77Return const>& condition) = 0;

    // dispatcher, while Running: the return of the operation at index, kept with it in the stack
    virtual std::shared_ptr<IIr77Return const> SetOperationReturn(std::size_t index, std::shared_ptr<IIr77Return const> const& ret) = 0;

    // owner, once Complete or Failed: what the run ended with
    virtual std::shared_ptr<IIr77Return const> RunCondition(std::shared_ptr<IIr77Return const>& condition) const = 0;

    // owner: Complete / Failed -> Released (delists the stack)
    virtual std::shared_ptr<IIr77Return const> Release() = 0;

    virtual ~IIr77Stack() = default;

}* PIr77Stack;
}  // namespace NSIr77RT

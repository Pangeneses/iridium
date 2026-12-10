#pragma once

#include <cstddef>
#include <memory>

#include "../interface/IIr77Enlisted.hpp"
#include "../interface/IIr77Patch.hpp"

#include "../types/Ir77Types.hpp"

namespace NSIr77RT {

struct IIr77Operand;
struct IIr77Iterator;
struct IIr77Return;

typedef struct IIr77Stack : virtual public IIr77Enlisted {
    IIr77Stack() = default;

    virtual std::shared_ptr<IIr77Return const> IsEmpty() const = 0;

    virtual std::shared_ptr<IIr77Return const> PushOperation(Ir77Operation operation) = 0;

    virtual std::shared_ptr<IIr77Return const> SealStack() = 0;

    virtual std::shared_ptr<IIr77Return const> IsSealed() const = 0;

    virtual std::shared_ptr<IIr77Return const> ForwardIterator(std::shared_ptr<IIr77Iterator>& itt) = 0;

    virtual std::shared_ptr<IIr77Return const> ReverseIterator(std::shared_ptr<IIr77Iterator>& itt) = 0;

    // ── Lifecycle ────────────────────────────────────────────────
    virtual std::shared_ptr<IIr77Return const> State(Ir77StackState& state) const = 0;

    // dispatcher: Sealed -> Queued, submitted and waiting for its run
    virtual std::shared_ptr<IIr77Return const> Queue() = 0;

    // dispatcher: Queued or Sealed -> Running on the calling thread, which claims every operand in the stack.
    // An operand held only for a moment is waited for; one still held elsewhere ends the stack Failed with Ir77OperationConflict.
    virtual std::shared_ptr<IIr77Return const> BeginRun() = 0;

    // dispatcher, the running thread: Running -> Complete, or -> Failed when condition isn't a success; frees the operands
    virtual std::shared_ptr<IIr77Return const> EndRun(std::shared_ptr<IIr77Return const>& condition) = 0;

   // dispatcher: Sealed or Queued -> Failed with condition, waking any Wait -- a stack that will never run.)
    virtual std::shared_ptr<IIr77Return const> Abort(std::shared_ptr<IIr77Return const>& condition) = 0;

    // owner: blocks while the stack is Queued or Running; Ir77InvalidOperation at once if it was never submitted
    virtual std::shared_ptr<IIr77Return const> Wait() const = 0;

    // dispatcher, while Running: the return of the operation at index, kept with it in the stack
    virtual std::shared_ptr<IIr77Return const> SetOperationReturn(std::size_t index, std::shared_ptr<IIr77Return const> const& ret) = 0;

    // owner, once Complete or Failed: what the run ended with
    virtual std::shared_ptr<IIr77Return const> RunCondition(std::shared_ptr<IIr77Return const>& condition) const = 0;

    // owner: Complete / Failed -> Released (delists the stack)
    virtual std::shared_ptr<IIr77Return const> Release() = 0;

    virtual ~IIr77Stack() = default;

}* PIr77Stack;
}  // namespace NSIr77RT

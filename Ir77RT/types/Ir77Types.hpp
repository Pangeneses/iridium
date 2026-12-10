#pragma once

#include <functional>

#include "../../Ir77RT/dictionary/IDIr77RET.hpp"

#include "../../Ir77RT/interface/IIr77Return.hpp"

namespace NSIr77RT {
// Ir77Enlisted: keeps the step's result in `result`; true when the step did not succeed
inline bool Failed(std::shared_ptr<IIr77Return const> const& step, std::shared_ptr<IIr77Return const>& result) {
    result = step;
    return step->ID() != GUIDIr77OperationSucceeded;
}

// what an Ir77Json value is

enum class Ir77JsonKind : std::uint8_t { Null, Bool, Number, String, Array, Object, Raw };

typedef struct Ir77Operator {
    Ir77GUID operand;
    Ir77GUID opcode;
    bool operator<(Ir77Operator const& o) const {
        if (opcode != o.opcode) return opcode < o.opcode;
        return operand < o.operand;
    }
} Ir77Operator;

struct IIr77Operand;

using Ir77Execute = std::function<std::shared_ptr<IIr77Return const>(std::shared_ptr<IIr77Operand> const& lhs, std::shared_ptr<IIr77Operand const> const& rhs)>;

// a stack's life, one way only: built, sealed, queued and run (by a dispatcher -- locally or across REDOS), read back, released
//   Open      push
//   Sealed    iterate, dispatch or submit
//   Queued    nothing -- submitted, waiting for its run
//   Running   nothing -- the dispatcher holds it and its operands, results aren't ready
//   Complete  read results
//   Failed    read results and the failure condition
//   Released  nothing -- delisted
// While Queued or Running the stack can't be read, released or delisted. While Running its operands refuse every
// call from anyone but the thread running it; queued stacks may share operands, and each sees them as they are when it runs.
enum class Ir77StackState { Open, Sealed, Queued, Running, Complete, Failed, Released };

typedef struct Ir77Operation {
    Ir77Operator op;
    std::shared_ptr<IIr77Operand> lhs;
    std::shared_ptr<IIr77Operand const> rhs;
    std::shared_ptr<IIr77Return const> ret;
} Ir77Operation;

typedef struct Ir77Slot {
    Ir77GUID type;
    std::function<std::shared_ptr<IIr77Return const>(std::shared_ptr<void> const& typed)> rule{};
} Ir77Slot;

using Ir77Layout = std::map<std::uint64_t, Ir77Slot>;

// who is touching an operand: one token per thread, the address of a thread-local -- unique while the thread lives
inline void const* Ir77ThreadToken() {
    thread_local char token{};
    return &token;
}

}  // namespace NSIr77RT

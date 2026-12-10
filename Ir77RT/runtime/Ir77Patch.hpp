#pragma once

#include <cstddef>
#include <cstdint>
#include <exception>
#include <map>
#include <memory>
#include <vector>

#include "../dictionary/IDIIr77MPVM.hpp"
#include "../dictionary/IDIr77MPVM.hpp"

#include "../interface/IIr77GUID.hpp"
#include "../interface/IIr77Enlisted.hpp"
#include "../interface/IIr77Patch.hpp"
#include "../interface/IIr77Stack.hpp"
#include "../interface/IIr77Iterator.hpp"
#include "../interface/IIr77Operand.hpp"

#include "Ir77Enlisted.hpp"
#include "Ir77GUID.hpp"

namespace NSIr77RT {

class Ir77Patch : public Ir77Enlisted, public IIr77Patch, public std::enable_shared_from_this<Ir77Patch> {
   public:
    Ir77Patch() {}

   public:
    std::shared_ptr<IIr77Return const> EnlistedAs(std::shared_ptr<IIr77GUID const>& uid) const {
        seat_shared_uuid<&GUIDIIr77Patch>(uid);

        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> MemberUuid(std::shared_ptr<IIr77GUID const>& uid) const {
        seat_shared_uuid<&GUIDIr77Patch>(uid);

        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> CollectionUuid(std::shared_ptr<IIr77GUID const>& uid) const {
        seat_shared_uuid<&GUIDIIr77MPVM>(uid);

        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    Ir77GUID QueryInterface(Ir77GUID iid, std::shared_ptr<void>& obj) {
        if (iid == GUIDIIr77Enlisted)
            obj = std::shared_ptr<IIr77Enlisted>(shared_from_this(), static_cast<IIr77Enlisted*>(this));

        else if (iid == GUIDIIr77Patch)
            obj = std::shared_ptr<IIr77Patch>(shared_from_this(), static_cast<IIr77Patch*>(this));

        else if (iid == GUIDIr77Patch)
            obj = std::shared_ptr<Ir77Patch>(shared_from_this(), static_cast<Ir77Patch*>(this));

        else
            return GUIDQueryFailed;

        return GUIDQuerySucceeded;
    }

    std::shared_ptr<IIr77Return const> AddOperation(Ir77Operator op, Ir77Execute execute) {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        if (execute == nullptr) return Ir77RETURN<Ir77InvalidOperation>(this, "Invalid function pointer.");

        // a second registration for the same pair is a configuration mistake, not a success
        if (!m_implementation.emplace(op, std::move(execute)).second)
            return Ir77RETURN<Ir77AlreadyConfigured>(this, "Operation already patched for this operand and opcode.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    // every patched operand/opcode pair -- the source for the server's metadata
    std::shared_ptr<IIr77Return const> Operations(std::vector<Ir77Operator>& ops) const {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        ops.clear();
        ops.reserve(m_implementation.size());

        for (auto const& [op, execute] : m_implementation) ops.push_back(op);

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> Forward(std::shared_ptr<IIr77Stack const>& stack) {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        if (!stack) return Ir77RETURN<Ir77InvalidPointer>(this, "Null stack.");

        auto stack_mut = std::const_pointer_cast<IIr77Stack>(stack);

        // Queued or Sealed -> Running on this thread, which now holds the stack and every operand in it.
        // If it fails the stack was never ours to run -- or, when an operand was held elsewhere, it has already ended Failed.
        std::shared_ptr<IIr77Return const> running = stack_mut->BeginRun();

        if (running->ID() != GUIDIr77OperationSucceeded) return running;

        std::shared_ptr<IIr77Iterator> fitt{};

        // every way out of the run goes through here: Running -> Complete / Failed, operands freed
        auto end_run = [&](std::shared_ptr<IIr77Return const> condition) -> std::shared_ptr<IIr77Return const> {
            if (fitt && condition->ID() != GUIDIr77OperationSucceeded) fitt->Delist(condition);

            stack_mut->EndRun(condition);

            return condition;
        };

        std::shared_ptr<IIr77Return const> iterated = stack_mut->ForwardIterator(fitt);

        // nothing to run is a finished run
        if (iterated->ID() == GUIDIr77Empty) return end_run(Ir77RETURN<Ir77OperationSucceeded>());

        if (iterated->ID() != GUIDIr77OperationSucceeded) return end_run(Ir77RETURN<Ir77MPVMError>(this, "Cannot acquire iterator."));

        std::int32_t step{1};

        // pass 1: every operation must be patched before any of them runs -- no half-run stacks
        for (fitt->IttBegin(); fitt->IttEndOfStack()->ID() != GUIDIr77True; fitt->IttMove(step)) {
            Ir77Operation operation{};

            if (fitt->IttCurrentOperation(operation)->ID() != GUIDIr77OperationSucceeded)
                return end_run(Ir77RETURN<Ir77MPVMError>(this, "Cannot acquire operation from stack."));

            if (!m_implementation.contains(operation.op))
                return end_run(Ir77RETURN<Ir77InvalidOperation>(this, "No operation patched for this operand and opcode."));
        }

        // pass 2: run -- index follows the iterator so each return goes back to its own operation
        std::size_t index{0};

        for (fitt->IttBegin(); fitt->IttEndOfStack()->ID() != GUIDIr77True; fitt->IttMove(step), ++index) {
            Ir77Operation operation{};

            if (fitt->IttCurrentOperation(operation)->ID() != GUIDIr77OperationSucceeded)
                return end_run(Ir77RETURN<Ir77MPVMError>(this, "Cannot acquire operation from stack."));

            // operand internals throw; nothing gets past here, or the stack is stuck in Running forever
            try {
                operation.ret = m_implementation.at(operation.op)(operation.lhs, operation.rhs);
            } catch (std::exception const& e) {
                operation.ret = Ir77RETURN<Ir77OperationFailed>(this, e.what());
            } catch (...) {
                operation.ret = Ir77RETURN<Ir77OperationFailed>(this, "Operation threw an unknown exception.");
            }

            if (!operation.ret) operation.ret = Ir77RETURN<Ir77OperationFailed>(this, "Operation returned no condition.");

            // every return is kept with its operation, the failing one included
            stack_mut->SetOperationReturn(index, operation.ret);

            // the operation's own return is the failure condition -- it says what actually went wrong
            if (operation.ret->ID() != GUIDIr77OperationSucceeded) return end_run(operation.ret);
        }

        return end_run(Ir77RETURN<Ir77OperationSucceeded>());
    }

   private:
    std::map<Ir77Operator, Ir77Execute> m_implementation{};
};

}  // namespace NSIr77RT
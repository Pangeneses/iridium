#pragma once

#include <atomic>
#include <chrono>
#include <algorithm>
#include <thread>
#include <cstddef>
#include <memory>
#include <vector>

#include "../dictionary/IDIIr77MPVM.hpp"
#include "../dictionary/IDIr77MPVM.hpp"

#include "../interface/IIr77GUID.hpp"
#include "../interface/IIr77Enlisted.hpp"
#include "../interface/IIr77Stack.hpp"
#include "../interface/IIr77Iterator.hpp"
#include "../interface/IIr77Operand.hpp"
#include "../interface/IIr77Return.hpp"

#include "Ir77GUID.hpp"

#include "Ir77Enlisted.hpp"
#include "Ir77Fitt.hpp"
#include "Ir77Ritt.hpp"

namespace NSIr77RT {

class Ir77Stack : public Ir77Enlisted, public IIr77Stack, public std::enable_shared_from_this<Ir77Stack> {
   public:
    Ir77Stack() {}

   public:
    std::shared_ptr<IIr77Return const> EnlistedAs(std::shared_ptr<IIr77GUID const>& uid) const {
        seat_shared_uuid<&GUIDIIr77Stack>(uid);

        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> MemberUuid(std::shared_ptr<IIr77GUID const>& uid) const {
        seat_shared_uuid<&GUIDIr77Stack>(uid);

        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> CollectionUuid(std::shared_ptr<IIr77GUID const>& uid) const {
        seat_shared_uuid<&GUIDIIr77MPVM>(uid);

        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    // delisting takes the iterators down with the stack, whichever interface it came through.
    // Not while Queued or Running: the dispatcher holds the stack and its operands until the run ends.
    std::shared_ptr<IIr77Return const> Delist(std::shared_ptr<IIr77Return const>& condition) {
        Ir77StackState state = m_stack_state.load(std::memory_order_acquire);

        if (state == Ir77StackState::Queued || state == Ir77StackState::Running)
            return Ir77RETURN<Ir77OperationConflict>(this, "Stack is submitted or running.");

        std::shared_ptr<IIr77Return const> result = Ir77Enlisted::Delist(condition);
        if (result->ID() != GUIDIr77OperationSucceeded) return result;

        m_stack_state.store(Ir77StackState::Released, std::memory_order_release);

        m_stack_state.notify_all();

        for (auto& weak : m_forward_iterators)
            if (auto fitt = weak.lock()) fitt->Delist(condition);
        for (auto& weak : m_reverse_iterators)
            if (auto ritt = weak.lock()) ritt->Delist(condition);

        return result;
    }

    Ir77GUID QueryInterface(Ir77GUID iid, std::shared_ptr<void>& obj) {
        if (iid == GUIDIIr77Enlisted)
            obj = std::shared_ptr<IIr77Enlisted>(shared_from_this(), static_cast<IIr77Enlisted*>(this));

        else if (iid == GUIDIIr77Stack)
            obj = std::shared_ptr<IIr77Stack>(shared_from_this(), static_cast<IIr77Stack*>(this));

        else if (iid == GUIDIr77Stack)
            obj = std::shared_ptr<Ir77Stack>(shared_from_this(), static_cast<Ir77Stack*>(this));

        else
            return GUIDQueryFailed;

        return GUIDQuerySucceeded;
    }

   public:
    std::shared_ptr<IIr77Return const> IsEmpty() const {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        if (m_data->empty())
            return Ir77RETURN<Ir77True>();

        else
            return Ir77RETURN<Ir77False>();
    }

    std::shared_ptr<IIr77Return const> PushOperation(Ir77Operation operation) {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        if (m_stack_state.load(std::memory_order_acquire) != Ir77StackState::Open) return Ir77RETURN<Ir77Sealed>(this, "Stack has been sealed.");

        m_data->push_back(std::move(operation));

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    // Open -> Sealed
    std::shared_ptr<IIr77Return const> SealStack() {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        Ir77StackState expected = Ir77StackState::Open;

        if (!m_stack_state.compare_exchange_strong(expected, Ir77StackState::Sealed, std::memory_order_acq_rel))
            return Ir77RETURN<Ir77Sealed>(this, "Stack has been sealed.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> IsSealed() const {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        if (m_stack_state.load(std::memory_order_acquire) != Ir77StackState::Open)
            return Ir77RETURN<Ir77True>();

        else
            return Ir77RETURN<Ir77False>();
    }

    std::shared_ptr<IIr77Return const> ForwardIterator(std::shared_ptr<IIr77Iterator>& itt) {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        std::shared_ptr<IIr77Return const> readable = Readable();
        if (readable->ID() != GUIDIr77OperationSucceeded) return readable;

        if (m_data->empty()) return Ir77RETURN<Ir77Empty>();

        std::shared_ptr<Ir77Fitt> fitt = std::make_shared<Ir77Fitt>(m_data);

        fitt->IttBegin();

        std::erase_if(m_forward_iterators, [](auto const& weak) { return weak.expired(); });

        m_forward_iterators.push_back(fitt);

        itt = fitt;

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> ReverseIterator(std::shared_ptr<IIr77Iterator>& itt) {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        std::shared_ptr<IIr77Return const> readable = Readable();
        if (readable->ID() != GUIDIr77OperationSucceeded) return readable;

        if (m_data->empty()) return Ir77RETURN<Ir77Empty>();

        std::shared_ptr<Ir77Ritt> ritt = std::make_shared<Ir77Ritt>(m_data);

        ritt->IttBegin();

        std::erase_if(m_reverse_iterators, [](auto const& weak) { return weak.expired(); });

        m_reverse_iterators.push_back(ritt);

        itt = ritt;

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    // ── Lifecycle ────────────────────────────────────────────────
   public:
    std::shared_ptr<IIr77Return const> State(Ir77StackState& state) const {
        state = m_stack_state.load(std::memory_order_acquire);

        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    // dispatcher: Sealed -> Queued; the state moves in one step, so one stack can't be submitted twice
    std::shared_ptr<IIr77Return const> Queue() {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        Ir77StackState expected = Ir77StackState::Sealed;

        if (!m_stack_state.compare_exchange_strong(expected, Ir77StackState::Queued, std::memory_order_acq_rel))
            return Ir77RETURN<Ir77InvalidOperation>(this, "Stack must be sealed and not yet submitted.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    // dispatcher: Queued or Sealed -> Running on this thread. Every operand is claimed before the stack shows Running,
    // so anyone who sees Running knows the operands are already held.
    std::shared_ptr<IIr77Return const> BeginRun() {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        if (!TakeRun()) return Ir77RETURN<Ir77InvalidOperation>(this, "Stack must be sealed or queued, and not yet run.");

        std::shared_ptr<IIr77Return const> claimed = ClaimOperands(Ir77ThreadToken());

        // an operand still held elsewhere: nothing has run, the stack ends Failed
        if (claimed->ID() != GUIDIr77OperationSucceeded) {
            Finish(claimed, nullptr);
            return claimed;
        }

        m_stack_state.store(Ir77StackState::Running, std::memory_order_release);

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    // dispatcher, the running thread: Running -> Complete / Failed, then the operands are freed and Wait wakes.
    std::shared_ptr<IIr77Return const> EndRun(std::shared_ptr<IIr77Return const>& condition) {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        if (m_stack_state.load(std::memory_order_acquire) != Ir77StackState::Running) return Ir77RETURN<Ir77InvalidOperation>(this, "Stack is not running.");

        if (m_runner.load(std::memory_order_acquire) != Ir77ThreadToken()) return Ir77RETURN<Ir77OperationConflict>(this, "Only the running thread can end the run.");

        Finish(condition, Ir77ThreadToken());

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    // dispatcher: Sealed or Queued -> Failed, for a stack that will never run (a server shutting down with work queued)
    std::shared_ptr<IIr77Return const> Abort(std::shared_ptr<IIr77Return const>& condition) {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        if (!TakeRun()) return Ir77RETURN<Ir77InvalidOperation>(this, "Only a sealed or queued stack can be aborted.");

        std::shared_ptr<IIr77Return const> aborted = condition && condition->ID() != GUIDIr77OperationSucceeded
                                                         ? condition
                                                         : Ir77RETURN<Ir77OperationFailed>(this, "Stack aborted.");

        Finish(aborted, nullptr);

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    // owner: blocks while Queued or Running, woken by Finish
    std::shared_ptr<IIr77Return const> Wait() const {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        Ir77StackState state = m_stack_state.load(std::memory_order_acquire);

        if (state == Ir77StackState::Open || state == Ir77StackState::Sealed)
            return Ir77RETURN<Ir77InvalidOperation>(this, "Stack has not been submitted.");

        if (state == Ir77StackState::Running && m_runner.load(std::memory_order_acquire) == Ir77ThreadToken())
            return Ir77RETURN<Ir77OperationConflict>(this, "The running thread can't wait for its own run.");

        while (state == Ir77StackState::Queued || state == Ir77StackState::Running) {
            m_stack_state.wait(state, std::memory_order_acquire);
            state = m_stack_state.load(std::memory_order_acquire);
        }

        // finished, but the runner may still be letting the operands go: done when it has
        while (m_runner.load(std::memory_order_acquire) != nullptr) std::this_thread::yield();

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    // dispatcher, the running thread: the owner can't read until EndRun, so nothing else is looking at m_data
    std::shared_ptr<IIr77Return const> SetOperationReturn(std::size_t index, std::shared_ptr<IIr77Return const> const& ret) {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        if (m_stack_state.load(std::memory_order_acquire) != Ir77StackState::Running) return Ir77RETURN<Ir77InvalidOperation>(this, "Stack is not running.");

        if (m_runner.load(std::memory_order_acquire) != Ir77ThreadToken()) return Ir77RETURN<Ir77OperationConflict>(this, "Only the running thread can write results.");

        if (index >= m_data->size()) return Ir77RETURN<Ir77OutOfRange>(this, "No operation at that index.");

        (*m_data)[index].ret = ret;

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    // owner, once Complete or Failed
    std::shared_ptr<IIr77Return const> RunCondition(std::shared_ptr<IIr77Return const>& condition) const {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        Ir77StackState state = m_stack_state.load(std::memory_order_acquire);

        if (state != Ir77StackState::Complete && state != Ir77StackState::Failed)
            return Ir77RETURN<Ir77ProcessNotComplete>(this, "Stack has not finished running.");

        condition = m_run_condition;

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    // owner: Complete / Failed -> Released
    std::shared_ptr<IIr77Return const> Release() {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        Ir77StackState state = m_stack_state.load(std::memory_order_acquire);

        if (state != Ir77StackState::Complete && state != Ir77StackState::Failed)
            return Ir77RETURN<Ir77ProcessNotComplete>(this, "Stack has not finished running.");

        std::shared_ptr<IIr77Return const> released = Ir77RETURN<Ir77ProcessComplete>(this, "Stack released.");

        return Delist(released);
    }

   private:
    // iterators point into m_data: none while Open (a push would move the vector and leave them dangling),
    // none while Queued, none while Running except for the running thread itself, none once Released
    std::shared_ptr<IIr77Return const> Readable() const {
        switch (m_stack_state.load(std::memory_order_acquire)) {
            case Ir77StackState::Open:
                return Ir77RETURN<Ir77InvalidOperation>(this, "Stack must be sealed before iterating.");
            case Ir77StackState::Queued:
                return Ir77RETURN<Ir77ProcessNotComplete>(this, "Stack is waiting to run.");
            case Ir77StackState::Running:
                if (m_runner.load(std::memory_order_acquire) == Ir77ThreadToken()) return Ir77RETURN<Ir77OperationSucceeded>();
                return Ir77RETURN<Ir77ProcessNotComplete>(this, "Stack is running.");
            case Ir77StackState::Released:
                return Ir77RETURN<Ir77Invalidated>(this, "Stack has been released.");
            default:
                return Ir77RETURN<Ir77OperationSucceeded>();
        }
    }

    // the one way into a run: the stack must be Sealed or Queued, and only one thread can take it
    bool TakeRun() {
        auto runnable = [this] {
            Ir77StackState state = m_stack_state.load(std::memory_order_acquire);
            return state == Ir77StackState::Sealed || state == Ir77StackState::Queued;
        };

        if (!runnable()) return false;

        void const* expected = nullptr;

        if (!m_runner.compare_exchange_strong(expected, Ir77ThreadToken(), std::memory_order_acq_rel)) return false;

        // it may have finished between the look and the take
        if (!runnable()) {
            m_runner.store(nullptr, std::memory_order_release);
            return false;
        }

        return true;
    }

    // every operand in the stack, once each -- the same operand can appear in many operations
    std::vector<std::shared_ptr<IIr77Operand const>> Operands() const {
        std::vector<std::shared_ptr<IIr77Operand const>> operands{};

        auto add = [&](std::shared_ptr<IIr77Operand const> const& operand) {
            if (!operand) return;
            if (std::find(operands.begin(), operands.end(), operand) == operands.end()) operands.push_back(operand);
        };

        for (auto const& operation : *m_data) {
            add(operation.lhs);
            add(operation.rhs);
        }

        return operands;
    }

    // all or nothing, and never holding some while waiting for others: one busy operand gives every claim back,
    // pauses, and retries the whole set -- so two stacks after the same operands can't block each other.
    // Gives up only if the operands stay busy for all of m_claim_patience.
    std::shared_ptr<IIr77Return const> ClaimOperands(void const* owner) {
        std::vector<std::shared_ptr<IIr77Operand const>> operands = Operands();

        // one global order: stacks after the same operands go for the same one first, so one wins outright
        std::sort(operands.begin(), operands.end(), [](auto const& a, auto const& b) { return std::less<>{}(a.get(), b.get()); });

        auto deadline = std::chrono::steady_clock::now() + m_claim_patience;

        std::chrono::microseconds pause{10};

        for (;;) {
            std::size_t taken = 0;

            while (taken < operands.size() && operands[taken]->Claim(owner, nullptr)->ID() == GUIDIr77OperationSucceeded) ++taken;

            if (taken == operands.size()) return Ir77RETURN<Ir77OperationSucceeded>();

            for (std::size_t j = 0; j <= taken && j < operands.size(); ++j) operands[j]->Unclaim(owner);

            if (std::chrono::steady_clock::now() >= deadline) break;

            std::this_thread::sleep_for(pause);

            pause = std::min(pause * 2, std::chrono::microseconds{1000});
        }

        return Ir77RETURN<Ir77OperationConflict>(this, "An operand in the stack stayed held elsewhere.");
    }

    void UnclaimOperands(void const* owner) {
        for (auto const& operand : Operands()) operand->Unclaim(owner);
    }

    // -> Complete / Failed, then free the operands held by owner (nullptr: none held), then wake every Wait.
    // The condition is written before the state, so whoever sees Complete or Failed also sees the condition;
    // the operands are freed after the state, so while a stack shows Running its operands are always held.
    void Finish(std::shared_ptr<IIr77Return const> const& condition, void const* owner) {
        m_run_condition = condition;

        bool failed = !condition || condition->ID() != GUIDIr77OperationSucceeded;

        m_stack_state.store(failed ? Ir77StackState::Failed : Ir77StackState::Complete, std::memory_order_release);

        if (owner) UnclaimOperands(owner);

        m_runner.store(nullptr, std::memory_order_release);

        m_stack_state.notify_all();
    }

    // ── Data ─────────────────────────────────────────────────────
   private:
    std::atomic<Ir77StackState> m_stack_state{Ir77StackState::Open};

    // the thread running the stack, while Running
    std::atomic<void const*> m_runner{nullptr};

    // how long BeginRun waits for an operand someone else is holding
    static constexpr std::chrono::milliseconds m_claim_patience{250};

    std::shared_ptr<IIr77Return const> m_run_condition{nullptr};

    // weak: the stack only needs to reach live iterators to invalidate them, not keep dead ones alive
    std::vector<std::weak_ptr<Ir77Fitt>> m_forward_iterators{};

    std::vector<std::weak_ptr<Ir77Ritt>> m_reverse_iterators{};

    std::shared_ptr<std::vector<Ir77Operation>> m_data{std::make_shared<std::vector<Ir77Operation>>()};
};

}  // namespace NSIr77RT

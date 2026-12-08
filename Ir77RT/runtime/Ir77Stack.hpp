#pragma once

#include <atomic>
#include <chrono>
#include <cstddef>
#include <memory>
#include <vector>

#include "../dictionary/IDIIr77MPVM.hpp"
#include "../dictionary/IDIr77MPVM.hpp"

#include "../interface/IIr77GUID.hpp"
#include "../interface/IIr77Enlisted.hpp"
#include "../interface/IIr77Stack.hpp"
#include "../interface/IIr77Iterator.hpp"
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

    // delisting takes the iterators down with the stack, whichever interface it came through
    std::shared_ptr<IIr77Return const> Delist(std::shared_ptr<IIr77Return const>& condition) {
        std::shared_ptr<IIr77Return const> result = Ir77Enlisted::Delist(condition);
        if (result->ID() != GUIDIr77OperationSucceeded) return result;

        m_stack_state.store(Ir77StackState::Released, std::memory_order_release);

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

    std::shared_ptr<IIr77Return const> ForwardIterator(std::shared_ptr<IIr77Iterator const>& itt) {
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

    std::shared_ptr<IIr77Return const> ReverseIterator(std::shared_ptr<IIr77Iterator const>& itt) {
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

    // dispatcher: Sealed -> Running
    std::shared_ptr<IIr77Return const> BeginRun() {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        Ir77StackState expected = Ir77StackState::Sealed;

        if (!m_stack_state.compare_exchange_strong(expected, Ir77StackState::Running, std::memory_order_acq_rel))
            return Ir77RETURN<Ir77InvalidOperation>(this, "Stack must be sealed and not yet run.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    // dispatcher: Running -> Complete / Failed
    // the condition is written before the state changes, so whoever sees Complete or Failed also sees the condition
    std::shared_ptr<IIr77Return const> EndRun(std::shared_ptr<IIr77Return const>& condition) {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        if (m_stack_state.load(std::memory_order_acquire) != Ir77StackState::Running) return Ir77RETURN<Ir77InvalidOperation>(this, "Stack is not running.");

        m_run_condition = condition;

        bool failed = !condition || condition->ID() != GUIDIr77OperationSucceeded;

        m_stack_state.store(failed ? Ir77StackState::Failed : Ir77StackState::Complete, std::memory_order_release);

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    // dispatcher, while Running: the owner can't read until EndRun, so nothing else is looking at m_data
    std::shared_ptr<IIr77Return const> SetOperationReturn(std::size_t index, std::shared_ptr<IIr77Return const> const& ret) {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        if (m_stack_state.load(std::memory_order_acquire) != Ir77StackState::Running) return Ir77RETURN<Ir77InvalidOperation>(this, "Stack is not running.");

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
    // none while Running (results aren't ready), none once Released
    std::shared_ptr<IIr77Return const> Readable() const {
        switch (m_stack_state.load(std::memory_order_acquire)) {
            case Ir77StackState::Open:
                return Ir77RETURN<Ir77InvalidOperation>(this, "Stack must be sealed before iterating.");
            case Ir77StackState::Running:
                return Ir77RETURN<Ir77ProcessNotComplete>(this, "Stack is running.");
            case Ir77StackState::Released:
                return Ir77RETURN<Ir77Invalidated>(this, "Stack has been released.");
            default:
                return Ir77RETURN<Ir77OperationSucceeded>();
        }
    }

    // ── Data ─────────────────────────────────────────────────────
   private:
    std::atomic<Ir77StackState> m_stack_state{Ir77StackState::Open};

    std::shared_ptr<IIr77Return const> m_run_condition{nullptr};

    // weak: the stack only needs to reach live iterators to invalidate them, not keep dead ones alive
    std::vector<std::weak_ptr<Ir77Fitt>> m_forward_iterators{};

    std::vector<std::weak_ptr<Ir77Ritt>> m_reverse_iterators{};

    std::shared_ptr<std::vector<Ir77Operation>> m_data{std::make_shared<std::vector<Ir77Operation>>()};
};

}  // namespace NSIr77RT

#pragma once

#include <atomic>
#include <cstdint>
#include <map>
#include <memory>

#include "../interface/IIr77Enlisted.hpp"
#include "../interface/IIr77Operand.hpp"
#include "../interface/IIr77Return.hpp"

#include "../runtime/Ir77Return.hpp"
#include "../runtime/Ir77Enlisted.hpp"

namespace NSIr77RT {
class Ir77Operand : public Ir77Enlisted, public IIr77Operand {
   public:
    Ir77Operand() = default;

    std::shared_ptr<IIr77Return const> IsEmpty() const {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        Ir77Access access{*this};

        if (!access) return Ir77RETURN<Ir77OperationConflict>(this, "Operand is held by a running stack.");

        if (m_operand.empty()) {
            return Ir77RETURN<Ir77True>();
        } else {
            return Ir77RETURN<Ir77False>();
        }
    }

    std::shared_ptr<IIr77Return const> SealOperand() {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        Ir77Access access{*this};

        if (!access) return Ir77RETURN<Ir77OperationConflict>(this, "Operand is held by a running stack.");

        if (m_sealed.exchange(true, std::memory_order_acq_rel)) return Ir77RETURN<Ir77Sealed>(this, "Operand has been sealed.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> IsSealed() const {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        Ir77Access access{*this};

        if (!access) return Ir77RETURN<Ir77OperationConflict>(this, "Operand is held by a running stack.");

        if (m_sealed) {
            return Ir77RETURN<Ir77True>();
        } else {
            return Ir77RETURN<Ir77False>();
        }
    }

    // every write comes through here: valid, unsealed, a slot in the layout, the slot's VAR type, the slot's rule, then stored
    std::shared_ptr<IIr77Return const> SetIndexed(std::uint64_t const& at, std::shared_ptr<IIr77Enlisted const>& obj) {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        Ir77Access access{*this};

        if (!access) return Ir77RETURN<Ir77OperationConflict>(this, "Operand is held by a running stack.");

        if (m_sealed) return Ir77RETURN<Ir77Sealed>(this, "Operand has been sealed.");

        auto slot = Slots().find(at);

        if (slot == Slots().end()) return Ir77RETURN<Ir77KeyNotFound>(this, "No such slot in this operand's layout.");

        if (!obj) return Ir77RETURN<Ir77InvalidPointer>(this, "Null value for slot.");

        std::shared_ptr<void> typed{};

        if (const_cast<IIr77Enlisted*>(obj.get())->QueryInterface(slot->second.type, typed) != GUIDQuerySucceeded)
            return Ir77RETURN<Ir77InvalidArgument>(this, "Value is not the type this slot takes.");

        if (slot->second.rule) {
            std::shared_ptr<IIr77Return const> ruled = slot->second.rule(typed);

            if (!ruled) return Ir77RETURN<Ir77OperationFailed>(this, "Slot rule returned no condition.");

            if (ruled->ID() != GUIDIr77OperationSucceeded) return ruled;
        }

        m_operand[at] = obj;

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    // ── Claims ───────────────────────────────────────────────────
    std::shared_ptr<IIr77Return const> Claim(void const* owner, void const* from) const {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        if (!owner) return Ir77RETURN<Ir77InvalidPointer>(this, "Claim needs an owner.");

        // reserve first: from here on no new single-call hold can start, so a busy operand frees up for the claim
        // within moments instead of losing every race to a caller that keeps touching it
        void const* reserved = nullptr;

        if (!m_reserved.compare_exchange_strong(reserved, owner, std::memory_order_acq_rel) && reserved != owner)
            return Ir77RETURN<Ir77OperationConflict>(this, "Operand is being claimed by another owner.");

        void const* expected = from;

        if (!m_owner.compare_exchange_strong(expected, owner, std::memory_order_acq_rel))
            return Ir77RETURN<Ir77OperationConflict>(this, "Operand is held by another owner.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    // gives up the claim, and the reservation of a claim that never completed
    std::shared_ptr<IIr77Return const> Unclaim(void const* owner) const {
        void const* expected = owner;

        m_owner.compare_exchange_strong(expected, nullptr, std::memory_order_acq_rel);

        expected = owner;

        m_reserved.compare_exchange_strong(expected, nullptr, std::memory_order_acq_rel);

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    // the operand type's slots, for metadata and for whoever fills it
    std::shared_ptr<IIr77Return const> Layout(Ir77Layout& layout) const {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        Ir77Access access{*this};

        if (!access) return Ir77RETURN<Ir77OperationConflict>(this, "Operand is held by a running stack.");

        layout = Slots();

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    // reading stays allowed once sealed -- sealing only stops writes
    std::shared_ptr<IIr77Return const> GetIndexed(std::uint64_t const& at, std::shared_ptr<IIr77Enlisted const>& obj) const {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        Ir77Access access{*this};

        if (!access) return Ir77RETURN<Ir77OperationConflict>(this, "Operand is held by a running stack.");

        auto found = m_operand.find(at);

        if (found == m_operand.end()) {
            obj = nullptr;
            return Ir77RETURN<Ir77KeyNotFound>(this, "Operand slot is empty.");
        }

        obj = found->second;

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

   private:
    // one call's hold on the operand: through if this thread already owns it (the running stack's thread),
    // otherwise takes it for the call and gives it back after -- false if anyone else holds it
    class Ir77Access {
       public:
        explicit Ir77Access(Ir77Operand const& operand) : m_operand(operand), m_token(Ir77ThreadToken()) {
            void const* expected = nullptr;

            void const* reserved = m_operand.m_reserved.load(std::memory_order_acquire);

            if (m_operand.m_owner.load(std::memory_order_acquire) == m_token)
                m_ok = true;
            else if (reserved && reserved != m_token)
                m_ok = false;
            else
                m_ok = m_held = m_operand.m_owner.compare_exchange_strong(expected, m_token, std::memory_order_acq_rel);
        }

        ~Ir77Access() {
            if (m_held) m_operand.m_owner.store(nullptr, std::memory_order_release);
        }

        Ir77Access(Ir77Access const&) = delete;
        Ir77Access& operator=(Ir77Access const&) = delete;

        explicit operator bool() const { return m_ok; }

       private:
        Ir77Operand const& m_operand;
        void const* m_token{nullptr};
        bool m_ok{false};
        bool m_held{false};
    };

    // who holds the operand: nullptr, or the token of the thread holding it
    mutable std::atomic<void const*> m_owner{nullptr};

    // a claim on its way in: while set, no new single-call hold starts for anyone but the claimant
    mutable std::atomic<void const*> m_reserved{nullptr};

   protected:
    // each operand type declares its layout once -- typically a static inline const Ir77Layout in the class:
    //   {{ID_VALUE, {GUIDOPIr77MaxPath, &Ir77MaxPath::CheckLength}}, {ID_RETURN, {GUIDIIr77Enlisted}}}
    virtual Ir77Layout const& Slots() const = 0;

    std::atomic<bool> m_sealed{false};

    std::map<std::uint64_t, std::shared_ptr<IIr77Enlisted const>> m_operand;
};

}  // namespace NSIr77RT

#pragma once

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

        if (m_operand.empty()) {
            return Ir77RETURN<Ir77True>();
        } else {
            return Ir77RETURN<Ir77False>();
        }
    }

    std::shared_ptr<IIr77Return const> SealOperand() {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        if (m_sealed) return Ir77RETURN<Ir77Sealed>(this, "Operand has been sealed.");

        m_sealed = true;

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> IsSealed() const {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        if (m_sealed) {
            return Ir77RETURN<Ir77True>();
        } else {
            return Ir77RETURN<Ir77False>();
        }
    }

    // every write comes through here: valid, unsealed, a slot in the layout, the slot's VAR type, the slot's rule, then stored
    std::shared_ptr<IIr77Return const> SetIndexed(std::uint64_t const& at, std::shared_ptr<IIr77Enlisted const>& obj) {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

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

    // the operand type's slots, for metadata and for whoever fills it
    std::shared_ptr<IIr77Return const> Layout(Ir77Layout& layout) const {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        layout = Slots();

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    // reading stays allowed once sealed -- sealing only stops writes
    std::shared_ptr<IIr77Return const> GetIndexed(std::uint64_t const& at, std::shared_ptr<IIr77Enlisted const>& obj) const {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        auto found = m_operand.find(at);

        if (found == m_operand.end()) {
            obj = nullptr;
            return Ir77RETURN<Ir77KeyNotFound>(this, "Operand slot is empty.");
        }

        obj = found->second;

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

   protected:
    // each operand type declares its layout once -- typically a static inline const Ir77Layout in the class:
    //   {{ID_VALUE, {GUIDOPIr77MaxPath, &Ir77MaxPath::CheckLength}}, {ID_RETURN, {GUIDIIr77Enlisted}}}
    virtual Ir77Layout const& Slots() const = 0;

    bool m_sealed{false};

    std::map<std::uint64_t, std::shared_ptr<IIr77Enlisted const>> m_operand;
};

}  // namespace NSIr77RT

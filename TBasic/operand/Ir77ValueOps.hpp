#pragma once

#include <memory>

#include "../../Ir77RT/dictionary/IDIr77VAR.hpp"

#include "../dictionary/IDMIr77TBASIC.hpp"

#include "../../Ir77RT/interface/IIr77Enlisted.hpp"
#include "../../Ir77RT/interface/IIr77Operand.hpp"
#include "../../Ir77RT/interface/IIr77Return.hpp"

#include "../../Ir77RT/runtime/Ir77Return.hpp"
#include "../../Ir77RT/runtime/Ir77VAR.hpp"

using namespace NSIr77RT;

namespace NSIr77TBasic {
// The operations every TBasic operand repeats, written once per VAR type. Derived is the operand class; V the VAR its ID_VALUE holds.
//   Assign   lhs.VALUE  <- rhs.VALUE
//   Get      lhs.RETURN <- lhs.VALUE
//   Equal / Not          lhs.RETURN <- Boolean(lhs op rhs)
//   Lesser / Greater     (Ir77OrderOps only)
// Values are compared as they are, or through Derived::CompareKey(value) when the operand declares one (hex by magnitude, dates by year first).
// The slot layout already checked every value on the way in, so nothing here validates again.
template <typename Derived, typename V, Ir77GUID* VarGuid>
struct Ir77ValueOps {
    static std::shared_ptr<IIr77Return const> Assign(std::shared_ptr<IIr77Operand> const& lhs, std::shared_ptr<IIr77Operand const> const& rhs) {
        // an empty slot leaves enlisted null, and Unbox reports it as the invalid side
        std::shared_ptr<IIr77Enlisted const> enlisted_rhs;

        rhs->GetIndexed(ID_VALUE, enlisted_rhs);

        if (!Unbox(enlisted_rhs)) return Ir77RETURN<Ir77OperationFailed>(nullptr, "Invalid RHS Operand.");

        return lhs->SetIndexed(ID_VALUE, enlisted_rhs);
    }

    static std::shared_ptr<IIr77Return const> Get(std::shared_ptr<IIr77Operand> const& lhs, std::shared_ptr<IIr77Operand const> const&) {
        // lhs's value copied into lhs's return slot -- rhs unused
        std::shared_ptr<IIr77Enlisted const> enlisted_lhs;

        std::shared_ptr<IIr77Return const> got = lhs->GetIndexed(ID_VALUE, enlisted_lhs);

        if (got->ID() != GUIDIr77OperationSucceeded) return got;

        return lhs->SetIndexed(ID_RETURN, enlisted_lhs);
    }

    static std::shared_ptr<IIr77Return const> Equal(std::shared_ptr<IIr77Operand> const& lhs, std::shared_ptr<IIr77Operand const> const& rhs) {
        return Compare(lhs, rhs, [](auto const& l, auto const& r) { return l == r; });
    }

    static std::shared_ptr<IIr77Return const> Not(std::shared_ptr<IIr77Operand> const& lhs, std::shared_ptr<IIr77Operand const> const& rhs) {
        return Compare(lhs, rhs, [](auto const& l, auto const& r) { return !(l == r); });
    }

   protected:
    static std::shared_ptr<IIr77VAR<V>> Unbox(std::shared_ptr<IIr77Enlisted const> const& enlisted) {
        if (!enlisted) return nullptr;

        return QueryAs<IIr77VAR<V>>(*VarGuid, std::const_pointer_cast<IIr77Enlisted>(enlisted).get());
    }

    // the value itself, or the operand's ordering key for it
    static decltype(auto) Key(typename V::type const& value) {
        if constexpr (requires { Derived::CompareKey(value); })
            return Derived::CompareKey(value);
        else
            return value;
    }

    // both values unboxed, compared through Key, and the Boolean written to lhs.RETURN
    template <typename Op>
    static std::shared_ptr<IIr77Return const> Compare(std::shared_ptr<IIr77Operand> const& lhs, std::shared_ptr<IIr77Operand const> const& rhs, Op op) {
        // an empty slot leaves enlisted null, and Unbox reports it as the invalid side
        std::shared_ptr<IIr77Enlisted const> enlisted_lhs;
        std::shared_ptr<IIr77Enlisted const> enlisted_rhs;

        lhs->GetIndexed(ID_VALUE, enlisted_lhs);

        rhs->GetIndexed(ID_VALUE, enlisted_rhs);

        auto raw_lhs = Unbox(enlisted_lhs);

        auto raw_rhs = Unbox(enlisted_rhs);

        if (!raw_lhs) return Ir77RETURN<Ir77OperationFailed>(nullptr, "Invalid LHS Operand.");

        if (!raw_rhs) return Ir77RETURN<Ir77OperationFailed>(nullptr, "Invalid RHS Operand.");

        auto ret = std::make_shared<Ir77VAR<Ir77Boolean>>();

        ret->Set(op(Key(raw_lhs->Get()), Key(raw_rhs->Get())));

        std::shared_ptr<IIr77Enlisted const> ret_immutable = ret;

        return lhs->SetIndexed(ID_RETURN, ret_immutable);
    }
};

// Ir77ValueOps plus ordering, for operands whose values have one
template <typename Derived, typename V, Ir77GUID* VarGuid>
struct Ir77OrderOps : public Ir77ValueOps<Derived, V, VarGuid> {
    static std::shared_ptr<IIr77Return const> Lesser(std::shared_ptr<IIr77Operand> const& lhs, std::shared_ptr<IIr77Operand const> const& rhs) {
        return Ir77OrderOps::Compare(lhs, rhs, [](auto const& l, auto const& r) { return l < r; });
    }

    static std::shared_ptr<IIr77Return const> Greater(std::shared_ptr<IIr77Operand> const& lhs, std::shared_ptr<IIr77Operand const> const& rhs) {
        return Ir77OrderOps::Compare(lhs, rhs, [](auto const& l, auto const& r) { return l > r; });
    }
};

}  // namespace NSIr77TBasic

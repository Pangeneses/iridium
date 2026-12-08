#pragma once

#include <chrono>
#include <memory>
#include <string>

#include "../../Ir77RT/dictionary/IDIr77VAR.hpp"

#include "../dictionary/IDOPIr77TBASIC.hpp"
#include "../dictionary/IDMIr77TBASIC.hpp"

#include "../../Ir77RT/interface/IIr77GUID.hpp"
#include "../../Ir77RT/interface/IIr77Enlisted.hpp"
#include "../../Ir77RT/interface/IIr77Patch.hpp"
#include "../../Ir77RT/interface/IIr77Operand.hpp"
#include "../../Ir77RT/interface/IIr77Return.hpp"

#include "../../Ir77RT/runtime/Ir77Enlisted.hpp"
#include "../../Ir77RT/runtime/Ir77Operand.hpp"
#include "../../Ir77RT/runtime/Ir77Return.hpp"

#include "../../Ir77RT/runtime/Ir77VAR.hpp"

#include "Ir77ValueOps.hpp"

#include "../../Ir77RT/dictionary/IDIIr77MPVM.hpp"

using namespace NSIr77RT;

namespace NSIr77TBasic {
class Ir77AlphaNumeric : public Ir77Operand, public std::enable_shared_from_this<Ir77AlphaNumeric>, public Ir77ValueOps<Ir77AlphaNumeric, Ir77String, &GUIDOPIr77String> {
   public:
    Ir77AlphaNumeric() {}

   public:
    std::shared_ptr<IIr77Return const> EnlistedAs(std::shared_ptr<IIr77GUID const>& uid) const {
        seat_shared_uuid<&GUIDIIr77Operand>(uid);

        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> MemberUuid(std::shared_ptr<IIr77GUID const>& uid) const {
        seat_shared_uuid<&GUIDOPIr77AlphaNumeric>(uid);

        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> CollectionUuid(std::shared_ptr<IIr77GUID const>& uid) const {
        seat_shared_uuid<&GUIDOPIr77TBasic>(uid);

        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    Ir77GUID QueryInterface(Ir77GUID iid, std::shared_ptr<void>& obj) {
        if (iid == GUIDIIr77Enlisted)
            obj = std::shared_ptr<IIr77Enlisted>(shared_from_this(), static_cast<IIr77Enlisted*>(this));

        else if (iid == GUIDIIr77Operand)
            obj = std::shared_ptr<IIr77Operand>(shared_from_this(), static_cast<IIr77Operand*>(this));

        else if (iid == GUIDOPIr77AlphaNumeric)
            obj = std::shared_ptr<Ir77AlphaNumeric>(shared_from_this(), static_cast<Ir77AlphaNumeric*>(this));

        else
            return GUIDQueryFailed;

        return GUIDQuerySucceeded;
    }

   protected:
    // ID_VALUE holds this operand's own value as Ir77String, checked by IsValidAlphaNumeric; ID_RETURN takes any result (a Boolean from a compare)
    Ir77Layout const& Slots() const {
        static Ir77Layout const layout{{ID_VALUE, {GUIDOPIr77String, &Ir77AlphaNumeric::CheckValue}}, {ID_RETURN, {GUIDIIr77Enlisted}}};
        return layout;
    }

    // ID_VALUE's rule -- typed is already the Ir77String VAR, the layout checked it
    static std::shared_ptr<IIr77Return const> CheckValue(std::shared_ptr<void> const& typed) {
        auto raw = std::static_pointer_cast<IIr77VAR<Ir77String>>(typed);

        try {
            IsValidAlphaNumeric(raw->Get());
        } catch (std::domain_error const&) {
            return Ir77RETURN<Ir77OperationFailed>(nullptr, "Invalid Operand.");
        }

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

   public:
    static void IsValidAlphaNumeric(std::string const& input) {
        static const std::vector<char> Ir77AlphaNumericW{'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n', 'o', 'p',
                                                         'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z', 'A', 'B', 'C', 'D', 'E', 'F',
                                                         'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V',
                                                         'W', 'X', 'Y', 'Z', '0', '1', '2', '3', '4', '5', '6', '7', '8', '9'};

        for (char c : input) {
            if (std::find(Ir77AlphaNumericW.begin(), Ir77AlphaNumericW.end(), c) == Ir77AlphaNumericW.end()) {
                throw std::domain_error{"Non-AlphaNumeric character."};
            }
        }
    }

   private:
    std::shared_ptr<IIr77Patch> m_patch{nullptr};
};

}  // namespace NSIr77TBasic

#pragma once

#include <chrono>
#include <memory>
#include <string>
#include <mutex>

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

using namespace NSIr77RT;

static const std::vector<char> Ir77MMMNumeric{'0', '1', '2', '3', '4', '5', '6', '7', '8', '9'};

namespace NSIr77TBasic {
class Ir77MMM : public Ir77Operand, public std::enable_shared_from_this<Ir77MMM>, public Ir77OrderOps<Ir77MMM, Ir77String, &GUIDOPIr77String> {
   public:
    Ir77MMM() {}

   public:
    std::shared_ptr<IIr77Return const> EnlistedAs(std::shared_ptr<IIr77GUID const>& uid) const {
        seat_shared_uuid<&GUIDIIr77Operand>(uid);

        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> MemberUuid(std::shared_ptr<IIr77GUID const>& uid) const {
        seat_shared_uuid<&GUIDOPIr77MMM>(uid);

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

        else if (iid == GUIDOPIr77MMM)
            obj = std::shared_ptr<Ir77MMM>(shared_from_this(), static_cast<Ir77MMM*>(this));

        else
            return GUIDQueryFailed;

        return GUIDQuerySucceeded;
    }

   protected:
    // ID_VALUE holds this operand's own value as Ir77String, checked by IsValidStringMMM; ID_RETURN takes any result (a Boolean from a compare)
    Ir77Layout const& Slots() const {
        static Ir77Layout const layout{{ID_VALUE, {GUIDOPIr77String, &Ir77MMM::CheckValue}}, {ID_RETURN, {GUIDIIr77Enlisted}}};
        return layout;
    }

    // ID_VALUE's rule -- typed is already the Ir77String VAR, the layout checked it
    static std::shared_ptr<IIr77Return const> CheckValue(std::shared_ptr<void> const& typed) {
        auto raw = std::static_pointer_cast<IIr77VAR<Ir77String>>(typed);

        try {
            IsValidStringMMM(raw->Get());
        } catch (std::domain_error const&) {
            return Ir77RETURN<Ir77OperationFailed>(nullptr, "Invalid Operand.");
        }

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

   public:
    static void IsValidStringMMM(std::string const& mmm) {
        if (mmm.size() != 9) {
            throw std::domain_error{"Invalid Milestone size."};
        }

        if (!(mmm[1] == '.' && mmm[5] == '.')) {
            throw std::domain_error{"Invalid Milestone format."};
        }

        for (char c : mmm) {
            if (c == '.') continue;

            if (std::find(Ir77MMMNumeric.begin(), Ir77MMMNumeric.end(), c) == Ir77MMMNumeric.end()) {
                throw std::domain_error{"Invalid Milestone characters."};
            }
        }
    }

    static std::string StringFromTuple(std::tuple<uint32_t, uint32_t, uint32_t> const& mmm) {
        return std::to_string(std::get<0>(mmm)) + '.' + std::to_string(std::get<1>(mmm)) + '.' + std::to_string(std::get<2>(mmm));
    }

    static std::tuple<uint32_t, uint32_t, uint32_t> TupleFromString(std::string const& mmm) {
        try {
            IsValidStringMMM(mmm);
        } catch (std::domain_error) {
            throw std::invalid_argument{"Invalid Milestone String."};
        }

        std::tuple<uint32_t, uint32_t, uint32_t> out{};

        std::get<0>(out) = static_cast<uint32_t>(mmm[0] - '0');

        std::get<1>(out) = static_cast<uint32_t>(mmm[2] - '0') * 100 + static_cast<uint32_t>(mmm[3] - '0') * 10 + static_cast<uint32_t>(mmm[4] - '0');

        std::get<2>(out) = static_cast<uint32_t>(mmm[6] - '0') * 100 + static_cast<uint32_t>(mmm[7] - '0') * 10 + static_cast<uint32_t>(mmm[8] - '0');

        return out;
    }

   private:
    std::shared_ptr<IIr77Patch> m_patch{nullptr};

    mutable std::mutex g_persist_mutex;
};

}  // namespace NSIr77TBasic

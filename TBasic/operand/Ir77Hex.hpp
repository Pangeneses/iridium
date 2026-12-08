#pragma once

#include <algorithm>
#include <cctype>
#include <chrono>
#include <memory>
#include <string>
#include <utility>
#include <vector>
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

static std::vector<char> Ir77HexValidation{'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'A', 'a', 'B', 'b', 'C', 'c', 'D', 'd', 'E', 'e', 'F', 'f'};

namespace NSIr77TBasic {
class Ir77Hex : public Ir77Operand, public std::enable_shared_from_this<Ir77Hex>, public Ir77OrderOps<Ir77Hex, Ir77String, &GUIDOPIr77String> {
   public:
    Ir77Hex() {}

   public:
    std::shared_ptr<IIr77Return const> EnlistedAs(std::shared_ptr<IIr77GUID const>& uid) const {
        seat_shared_uuid<&GUIDIIr77Operand>(uid);

        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> MemberUuid(std::shared_ptr<IIr77GUID const>& uid) const {
        seat_shared_uuid<&GUIDOPIr77Hex>(uid);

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

        else if (iid == GUIDOPIr77Hex)
            obj = std::shared_ptr<Ir77Hex>(shared_from_this(), static_cast<Ir77Hex*>(this));

        else
            return GUIDQueryFailed;

        return GUIDQuerySucceeded;
    }

   protected:
    // ID_VALUE holds this operand's own value as Ir77String, checked by IsValidHEX; ID_RETURN takes any result (a Boolean from a compare)
    Ir77Layout const& Slots() const {
        static Ir77Layout const layout{{ID_VALUE, {GUIDOPIr77String, &Ir77Hex::CheckValue}}, {ID_RETURN, {GUIDIIr77Enlisted}}};
        return layout;
    }

    // ID_VALUE's rule -- typed is already the Ir77String VAR, the layout checked it
    static std::shared_ptr<IIr77Return const> CheckValue(std::shared_ptr<void> const& typed) {
        auto raw = std::static_pointer_cast<IIr77VAR<Ir77String>>(typed);

        try {
            IsValidHEX(raw->Get());
        } catch (std::domain_error const&) {
            return Ir77RETURN<Ir77OperationFailed>(nullptr, "Invalid Operand.");
        }

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

   public:
    // ordering key -- digit count without leading zeros, then the upper-cased digits; comparing the text puts "F" after "10" and "a" after "B"
    static std::pair<std::size_t, std::string> HexKey(std::string const& hex) {
        std::size_t first = hex.find_first_not_of('0');
        std::string digits = first == std::string::npos ? std::string{} : hex.substr(first);
        for (char& c : digits) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        return {digits.size(), digits};
    }

    static void IsValidHEX(std::string const& hex) {
        for (char c : hex) {
            if (std::find(Ir77HexValidation.begin(), Ir77HexValidation.end(), c) == Ir77HexValidation.end()) {
                throw std::domain_error{"Invalid Hex Character."};
            }
        }
    }

    // Equal, Not, Lesser and Greater compare by this -- hex by magnitude, not by text
    static std::pair<std::size_t, std::string> CompareKey(std::string const& value) { return HexKey(value); }

   private:
    std::shared_ptr<IIr77Patch> m_patch{nullptr};

    std::mutex g_persist_mutex;
};
}  // namespace NSIr77TBasic

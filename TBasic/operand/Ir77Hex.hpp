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

#include "../../Ir77RT/variable/Ir77VAR.hpp"

using namespace NSIr77RT;

static std::vector<char> Ir77HexValidation{'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'A', 'a', 'B', 'b', 'C', 'c', 'D', 'd', 'E', 'e', 'F', 'f'};

namespace NSIr77TBasic {
class Ir77Hex : public Ir77Enlisted, public Ir77Operand, public std::enable_shared_from_this<Ir77Hex> {
   public:
    Ir77Hex() {
        try {
            m_enlisted_uuid.Generate();
        } catch (std::invalid_argument a) {
            throw a;
        }

        m_enlisted = std::chrono::system_clock::now();
    }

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

   public:
    std::shared_ptr<IIr77Return const> SetIndexed(std::uint64_t const& at, std::shared_ptr<IIr77Enlisted const>& obj) {
        if (m_sealed) return Ir77RETURN<Ir77Sealed>(this, "Operand has been sealed.");

        // ID_VALUE holds this operand's own type; ID_RETURN takes any result (a Boolean from a compare)
        if (at == ID_VALUE) {
            auto raw = QueryAs<IIr77VAR<Ir77String>>(GUIDOPIr77String, std::const_pointer_cast<IIr77Enlisted>(obj).get());

            if (!raw.get()) return Ir77RETURN<Ir77OperationFailed>(nullptr, "Invalid RHS Operand.");

            try {
                IsValidHEX(raw->Get());
            } catch (std::domain_error) {
                return Ir77RETURN<Ir77OperationFailed>(nullptr, "Invalid Operand.");
            }
        }

        m_operand[at] = obj;

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

   public:
    static std::shared_ptr<IIr77Return const> Assign(std::shared_ptr<IIr77Operand const> lhs, std::shared_ptr<IIr77Operand const> rhs) {
        std::shared_ptr<IIr77Enlisted const> enlisted_rhs;
        rhs->GetIndexed(ID_VALUE, enlisted_rhs);

        auto rhs_mutable = std::const_pointer_cast<IIr77Operand>(rhs);

        auto raw = QueryAs<IIr77VAR<Ir77String>>(GUIDOPIr77String, std::const_pointer_cast<IIr77Enlisted>(enlisted_rhs).get());

        if (!raw.get()) return Ir77RETURN<Ir77OperationFailed>(nullptr, "Invalid RHS Operand.");

        try {
            IsValidHEX(raw->Get());
        } catch (std::domain_error) {
            return Ir77RETURN<Ir77OperationFailed>(nullptr, "Invalid Operand.");
        }

        auto lhs_mutable = std::const_pointer_cast<IIr77Operand>(lhs);

        return lhs_mutable->SetIndexed(ID_VALUE, enlisted_rhs);
    }

    static std::shared_ptr<IIr77Return const> Get(std::shared_ptr<IIr77Operand const> lhs, std::shared_ptr<IIr77Operand const> rhs) {
        // lhs's value copied into lhs's return slot -- rhs unused
        std::shared_ptr<IIr77Enlisted const> enlisted_lhs;

        std::shared_ptr<IIr77Return const> got = lhs->GetIndexed(ID_VALUE, enlisted_lhs);

        if (got->ID() != GUIDIr77OperationSucceeded) return got;

        auto lhs_mutable = std::const_pointer_cast<IIr77Operand>(lhs);

        return lhs_mutable->SetIndexed(ID_RETURN, enlisted_lhs);
    }

    static std::shared_ptr<IIr77Return const> Equal(std::shared_ptr<IIr77Operand const> lhs, std::shared_ptr<IIr77Operand const> rhs) {
        std::shared_ptr<IIr77Enlisted const> enlisted_lhs;
        lhs->GetIndexed(ID_VALUE, enlisted_lhs);

        std::shared_ptr<IIr77Enlisted const> enlisted_rhs;
        rhs->GetIndexed(ID_VALUE, enlisted_rhs);

        auto raw_lhs = QueryAs<IIr77VAR<Ir77String>>(GUIDOPIr77String, std::const_pointer_cast<IIr77Enlisted>(enlisted_lhs).get());

        auto raw_rhs = QueryAs<IIr77VAR<Ir77String>>(GUIDOPIr77String, std::const_pointer_cast<IIr77Enlisted>(enlisted_rhs).get());

        if (!raw_lhs.get()) return Ir77RETURN<Ir77OperationFailed>(nullptr, "Invalid LHS Operand.");

        try {
            IsValidHEX(raw_lhs->Get());
        } catch (std::domain_error) {
            return Ir77RETURN<Ir77OperationFailed>(nullptr, "Invalid Operand.");
        }

        if (!raw_rhs.get()) return Ir77RETURN<Ir77OperationFailed>(nullptr, "Invalid RHS Operand.");

        try {
            IsValidHEX(raw_rhs->Get());
        } catch (std::domain_error) {
            return Ir77RETURN<Ir77OperationFailed>(nullptr, "Invalid Operand.");
        }

        auto lhs_mutable = std::const_pointer_cast<IIr77Operand>(lhs);

        std::shared_ptr<Ir77VAR<Ir77Boolean>> ret = std::make_shared<Ir77VAR<Ir77Boolean>>();

        if (HexKey(raw_lhs->Get()) == HexKey(raw_rhs->Get())) {
            ret->Set(true);
        } else {
            ret->Set(false);
        }

        auto ret_immutable = std::shared_ptr<IIr77Enlisted const>(ret);

        return lhs_mutable->SetIndexed(ID_RETURN, ret_immutable);
    }

    static std::shared_ptr<IIr77Return const> Not(std::shared_ptr<IIr77Operand const> lhs, std::shared_ptr<IIr77Operand const> rhs) {
        std::shared_ptr<IIr77Enlisted const> enlisted_lhs;
        lhs->GetIndexed(ID_VALUE, enlisted_lhs);

        std::shared_ptr<IIr77Enlisted const> enlisted_rhs;
        rhs->GetIndexed(ID_VALUE, enlisted_rhs);

        auto raw_lhs = QueryAs<IIr77VAR<Ir77String>>(GUIDOPIr77String, std::const_pointer_cast<IIr77Enlisted>(enlisted_lhs).get());

        auto raw_rhs = QueryAs<IIr77VAR<Ir77String>>(GUIDOPIr77String, std::const_pointer_cast<IIr77Enlisted>(enlisted_rhs).get());

        if (!raw_lhs.get()) return Ir77RETURN<Ir77OperationFailed>(nullptr, "Invalid LHS Operand.");

        try {
            IsValidHEX(raw_lhs->Get());
        } catch (std::domain_error) {
            return Ir77RETURN<Ir77OperationFailed>(nullptr, "Invalid Operand.");
        }

        if (!raw_rhs.get()) return Ir77RETURN<Ir77OperationFailed>(nullptr, "Invalid RHS Operand.");

        try {
            IsValidHEX(raw_rhs->Get());
        } catch (std::domain_error) {
            return Ir77RETURN<Ir77OperationFailed>(nullptr, "Invalid Operand.");
        }

        auto lhs_mutable = std::const_pointer_cast<IIr77Operand>(lhs);

        std::shared_ptr<Ir77VAR<Ir77Boolean>> ret = std::make_shared<Ir77VAR<Ir77Boolean>>();

        if (HexKey(raw_lhs->Get()) != HexKey(raw_rhs->Get())) {
            ret->Set(true);
        } else {
            ret->Set(false);
        }

        auto ret_immutable = std::shared_ptr<IIr77Enlisted const>(ret);

        return lhs_mutable->SetIndexed(ID_RETURN, ret_immutable);
    }

    static std::shared_ptr<IIr77Return const> Lesser(std::shared_ptr<IIr77Operand const> lhs, std::shared_ptr<IIr77Operand const> rhs) {
        std::shared_ptr<IIr77Enlisted const> enlisted_lhs;
        lhs->GetIndexed(ID_VALUE, enlisted_lhs);

        std::shared_ptr<IIr77Enlisted const> enlisted_rhs;
        rhs->GetIndexed(ID_VALUE, enlisted_rhs);

        auto raw_lhs = QueryAs<IIr77VAR<Ir77String>>(GUIDOPIr77String, std::const_pointer_cast<IIr77Enlisted>(enlisted_lhs).get());

        auto raw_rhs = QueryAs<IIr77VAR<Ir77String>>(GUIDOPIr77String, std::const_pointer_cast<IIr77Enlisted>(enlisted_rhs).get());

        if (!raw_lhs.get()) return Ir77RETURN<Ir77OperationFailed>(nullptr, "Invalid LHS Operand.");

        try {
            IsValidHEX(raw_lhs->Get());
        } catch (std::domain_error) {
            return Ir77RETURN<Ir77OperationFailed>(nullptr, "Invalid Operand.");
        }

        if (!raw_rhs.get()) return Ir77RETURN<Ir77OperationFailed>(nullptr, "Invalid RHS Operand.");

        try {
            IsValidHEX(raw_rhs->Get());
        } catch (std::domain_error) {
            return Ir77RETURN<Ir77OperationFailed>(nullptr, "Invalid Operand.");
        }

        auto lhs_mutable = std::const_pointer_cast<IIr77Operand>(lhs);

        std::shared_ptr<Ir77VAR<Ir77Boolean>> ret = std::make_shared<Ir77VAR<Ir77Boolean>>();

        if (HexKey(raw_lhs->Get()) < HexKey(raw_rhs->Get())) {
            ret->Set(true);
        } else {
            ret->Set(false);
        }

        auto ret_immutable = std::shared_ptr<IIr77Enlisted const>(ret);

        return lhs_mutable->SetIndexed(ID_RETURN, ret_immutable);
    }

    static std::shared_ptr<IIr77Return const> Greater(std::shared_ptr<IIr77Operand const> lhs, std::shared_ptr<IIr77Operand const> rhs) {
        std::shared_ptr<IIr77Enlisted const> enlisted_lhs;
        lhs->GetIndexed(ID_VALUE, enlisted_lhs);

        std::shared_ptr<IIr77Enlisted const> enlisted_rhs;
        rhs->GetIndexed(ID_VALUE, enlisted_rhs);

        auto raw_lhs = QueryAs<IIr77VAR<Ir77String>>(GUIDOPIr77String, std::const_pointer_cast<IIr77Enlisted>(enlisted_lhs).get());

        auto raw_rhs = QueryAs<IIr77VAR<Ir77String>>(GUIDOPIr77String, std::const_pointer_cast<IIr77Enlisted>(enlisted_rhs).get());

        if (!raw_lhs.get()) return Ir77RETURN<Ir77OperationFailed>(nullptr, "Invalid LHS Operand.");

        try {
            IsValidHEX(raw_lhs->Get());
        } catch (std::domain_error) {
            return Ir77RETURN<Ir77OperationFailed>(nullptr, "Invalid Operand.");
        }

        if (!raw_rhs.get()) return Ir77RETURN<Ir77OperationFailed>(nullptr, "Invalid RHS Operand.");

        try {
            IsValidHEX(raw_rhs->Get());
        } catch (std::domain_error) {
            return Ir77RETURN<Ir77OperationFailed>(nullptr, "Invalid Operand.");
        }

        auto lhs_mutable = std::const_pointer_cast<IIr77Operand>(lhs);

        std::shared_ptr<Ir77VAR<Ir77Boolean>> ret = std::make_shared<Ir77VAR<Ir77Boolean>>();

        if (HexKey(raw_lhs->Get()) > HexKey(raw_rhs->Get())) {
            ret->Set(true);
        } else {
            ret->Set(false);
        }

        auto ret_immutable = std::shared_ptr<IIr77Enlisted const>(ret);

        return lhs_mutable->SetIndexed(ID_RETURN, ret_immutable);
    }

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

   private:
    std::shared_ptr<IIr77Patch> m_patch{nullptr};

    std::mutex g_persist_mutex;
};
}  // namespace NSIr77TBasic

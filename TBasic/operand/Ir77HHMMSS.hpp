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

namespace NSIr77TBasic {
class Ir77HHMMSS : public Ir77Operand, public std::enable_shared_from_this<Ir77HHMMSS>, public Ir77OrderOps<Ir77HHMMSS, Ir77String, &GUIDOPIr77String> {
   public:
    Ir77HHMMSS() {}

   public:
    std::shared_ptr<IIr77Return const> EnlistedAs(std::shared_ptr<IIr77GUID const>& uid) const {
        seat_shared_uuid<&GUIDIIr77Operand>(uid);

        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> MemberUuid(std::shared_ptr<IIr77GUID const>& uid) const {
        seat_shared_uuid<&GUIDOPIr77HHMMSS>(uid);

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

        else if (iid == GUIDOPIr77HHMMSS)
            obj = std::shared_ptr<Ir77HHMMSS>(shared_from_this(), static_cast<Ir77HHMMSS*>(this));

        else
            return GUIDQueryFailed;

        return GUIDQuerySucceeded;
    }

   protected:
    // ID_VALUE holds this operand's own value as Ir77String, checked by IsValidHHMMSS; ID_RETURN takes any result (a Boolean from a compare)
    Ir77Layout const& Slots() const {
        static Ir77Layout const layout{{ID_VALUE, {GUIDOPIr77String, &Ir77HHMMSS::CheckValue}}, {ID_RETURN, {GUIDIIr77Enlisted}}};
        return layout;
    }

    // ID_VALUE's rule -- typed is already the Ir77String VAR, the layout checked it
    static std::shared_ptr<IIr77Return const> CheckValue(std::shared_ptr<void> const& typed) {
        auto raw = std::static_pointer_cast<IIr77VAR<Ir77String>>(typed);

        try {
            IsValidHHMMSS(raw->Get());
        } catch (std::domain_error const&) {
            return Ir77RETURN<Ir77OperationFailed>(nullptr, "Invalid Operand.");
        }

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

   public:
    static std::shared_ptr<IIr77Return const> Current(std::shared_ptr<IIr77Operand> const& lhs, std::shared_ptr<IIr77Operand const> const& rhs) {
        std::time_t t = std::time(nullptr);

        std::tm now{};

        if (::localtime_r(&t, &now) == nullptr) {
            return Ir77RETURN<Ir77OperationFailed>(nullptr, "Local System Time creation failed.");
        }

        char buffer[9];

        size_t written = std::strftime(buffer, sizeof(buffer), "%H:%M:%S", &now);

        if (written == 0) {
            return Ir77RETURN<Ir77OperationFailed>(nullptr, "Local System Time creation failed.");
        }

        std::string str{buffer, written};

        try {
            IsValidHHMMSS(str);
        } catch (std::domain_error) {
            return Ir77RETURN<Ir77OperationFailed>(nullptr, "Local System Time creation failed.");
        }

        auto result = std::make_shared<Ir77VAR<Ir77String>>();
        result->Set(str);

        auto result_immutable = std::shared_ptr<IIr77Enlisted const>(result);

        return lhs->SetIndexed(ID_VALUE, result_immutable);
    }

    static void IsValidHHMMSS(std::string const& hhmmss) {
        if (hhmmss.size() != 8) {
            throw std::domain_error{"Invalid Time String."};
        }

        if (hhmmss[2] != ':' || hhmmss[5] != ':') {
            throw std::domain_error{"Invalid Time String."};
        }

        static const std::vector<std::string> hours{"00", "01", "02", "03", "04", "05", "06", "07", "08", "09", "10", "11",
                                                    "12", "13", "14", "15", "16", "17", "18", "19", "20", "21", "22", "23"};

        static const std::vector<std::string> minutes_seconds{"00", "01", "02", "03", "04", "05", "06", "07", "08", "09", "10", "11", "12", "13", "14",
                                                              "15", "16", "17", "18", "19", "20", "21", "22", "23", "24", "25", "26", "27", "28", "29",
                                                              "30", "31", "32", "33", "34", "35", "36", "37", "38", "39", "40", "41", "42", "43", "44",
                                                              "45", "46", "47", "48", "49", "50", "51", "52", "53", "54", "55", "56", "57", "58", "59"};

        if (std::find(hours.begin(), hours.end(), hhmmss.substr(0, 2)) == hours.end()) {
            throw std::domain_error{"Time String invalid hour."};
        }

        if (std::find(minutes_seconds.begin(), minutes_seconds.end(), hhmmss.substr(3, 2)) == minutes_seconds.end()) {
            throw std::domain_error{"Time String invalid minute."};
        }

        if (std::find(minutes_seconds.begin(), minutes_seconds.end(), hhmmss.substr(6, 2)) == minutes_seconds.end()) {
            throw std::domain_error{"Time String invalid second."};
        }
    }

    static std::tuple<uint8_t, uint8_t, uint8_t> TupleFromString(std::string const& hhmmss) {
        try {
            IsValidHHMMSS(hhmmss);
        } catch (std::domain_error) {
            throw std::invalid_argument{"Invalid System Time String."};
        }

        uint8_t hh = static_cast<uint8_t>(hhmmss[0] - '0') * 10 + static_cast<uint8_t>(hhmmss[1] - '0');
        uint8_t mm = static_cast<uint8_t>(hhmmss[3] - '0') * 10 + static_cast<uint8_t>(hhmmss[4] - '0');
        uint8_t ss = static_cast<uint8_t>(hhmmss[6] - '0') * 10 + static_cast<uint8_t>(hhmmss[7] - '0');

        return {hh, mm, ss};
    }

   private:
    std::shared_ptr<IIr77Patch> m_patch{nullptr};

    mutable std::mutex g_persist_mutex;
};

}  // namespace NSIr77TBasic

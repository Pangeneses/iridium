#pragma once

#include <chrono>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>

#include "../../Ir77RT/dictionary/IDIIr77MPVM.hpp"

#include "../../Ir77RT/interface/IIr77GUID.hpp"
#include "../../Ir77RT/interface/IIr77Dictionary.hpp"
#include "../../Ir77RT/interface/IIr77Enlisted.hpp"
#include "../../Ir77RT/interface/IIr77Return.hpp"

#include "../../Ir77RT/runtime/Ir77GUID.hpp"
#include "../../Ir77RT/runtime/Ir77Enlisted.hpp"
#include "../../Ir77RT/runtime/Ir77Return.hpp"

namespace NSIr77RT {

inline Ir77GUID GUIDIr77TBASIC{(static_cast<unsigned __int128>(0x17981EE95A6149AD) << 64) | 0x9ABCC3D2AAE6CD2F};

class IDIr7TBASIC : public Ir77Enlisted, public IIr77Dictionary, public std::enable_shared_from_this<IDIr7TBASIC> {
   public:
    IDIr7TBASIC() {
        m_enlisted = std::chrono::system_clock::now();

        try {
            m_enlisted_uuid.Generate();
        } catch (std::invalid_argument a) {
            throw a;
        }
    }

    // ── IIr77Enlisted ────────────────────────────────────────────
   public:
    std::shared_ptr<IIr77Return const> EnlistedAs(std::shared_ptr<IIr77GUID const>& uid) const {
        seat_shared_uuid<&GUIDIIr77Dictionary>(uid);

        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> MemberUuid(std::shared_ptr<IIr77GUID const>& uid) const {
        seat_shared_uuid<&GUIDIr77TBASIC>(uid);
        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> CollectionUuid(std::shared_ptr<IIr77GUID const>& uid) const {
        seat_shared_uuid<&GUIDIr77TBASIC>(uid);
        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    Ir77GUID QueryInterface(Ir77GUID iid, std::shared_ptr<void>& obj) {
        if (iid == GUIDIIr77Enlisted)
            obj = std::shared_ptr<IIr77Enlisted>(shared_from_this(), static_cast<IIr77Enlisted*>(this));

        else if (iid == GUIDIIr77Dictionary)
            obj = std::shared_ptr<IIr77Dictionary>(shared_from_this(), static_cast<IIr77Dictionary*>(this));

        else if (iid == GUIDIr77TBASIC)
            obj = std::shared_ptr<IDIr7TBASIC>(shared_from_this(), static_cast<IDIr7TBASIC*>(this));

        else
            return GUIDQueryFailed;

        return GUIDQuerySucceeded;
    }

    // ── IIr77Dictionary ──────────────────────────────────────────
   public:
    IIr77GUID const* Collection() const { return const_cast<IIr77GUID*>(static_cast<IIr77GUID const*>(&GUIDIr77TBASIC)); }

    // the GUID registered under a name -- throws std::out_of_range when the name isn't in this dictionary
    IIr77GUID const* Member(std::string const& member) const {
        auto found = m_index.find(member);

        if (found == m_index.end()) throw std::out_of_range{"IDIr7TBASIC: unknown member '" + member + "'"};

        return found->second;
    }

    std::map<std::string, IIr77GUID const*> const& Index() const { return m_index; }

    // the name a GUID is registered under -- throws std::out_of_range when the GUID isn't in this dictionary
    std::string const& Name(IIr77GUID const& uid) const {
        for (auto const& [name, member] : m_index)
            if (*member == uid) return name;

        std::string str{};
        uid.ToString(str);
        throw std::out_of_range{"IDIr7TBASIC: unknown GUID " + str};
    }

   private:
    std::map<std::string, IIr77GUID const*> m_index{
        {"GUIDIr77TBASIC", &GUIDIr77TBASIC},
    };
};

}  // namespace NSIr77RT
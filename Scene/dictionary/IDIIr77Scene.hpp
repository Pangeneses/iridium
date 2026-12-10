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
#include "../../Ir77RT/runtime/Ir77Return.hpp"

using namespace NSIr77RT;

namespace NSIr77Scene {

// ---- collection ---------------------------------------------------------------------------------------------------------------------------------
inline Ir77GUID const GUIDIIr77Scene{(static_cast<unsigned __int128>(0xFF3BBC89C52846C6) << 64) | 0xB7ABC31A43D1E78D};

// ---- runtime -- World coordinates its peers ---------------------------------------------------------------------------------------------------
inline Ir77GUID const GUIDIIr77World{(static_cast<unsigned __int128>(0xDDCC1637E91D4094) << 64) | 0x8FF28A0358B7731E};
inline Ir77GUID const GUIDIIr77Model{(static_cast<unsigned __int128>(0x308F2E5EBF9F4F59) << 64) | 0xBC93710E13FB13DF};
inline Ir77GUID const GUIDIIr77View{(static_cast<unsigned __int128>(0xF932E0D060D54E7F) << 64) | 0xB3845F2DBB828B49};
inline Ir77GUID const GUIDIIr77Lighting{(static_cast<unsigned __int128>(0x78D08C0AC3324EFE) << 64) | 0x931E67E715BE0977};
inline Ir77GUID const GUIDIIr77Graph{(static_cast<unsigned __int128>(0x3982CB189CD5CBC7) << 64) | 0xB03ECF3F5C97B911};
inline Ir77GUID const GUIDIIr77Edit{(static_cast<unsigned __int128>(0xBCAC0A48A1A45E0D) << 64) | 0xB4EBF5AEE460F751};
inline Ir77GUID const GUIDIIr77Gizmo{(static_cast<unsigned __int128>(0xB361D26C514BB0F1) << 64) | 0xADBA9EE1FC4EF9E3};

// ---- glTF loader --------------------------------------------------------------------------------------------------------------------------------
inline Ir77GUID const GUIDIIr77Mesh{(static_cast<unsigned __int128>(0x559950D115614816) << 64) | 0x8B5D9A80F77061BF};
inline Ir77GUID const GUIDIIr77Light{(static_cast<unsigned __int128>(0x2B6D55D6CB7B4270) << 64) | 0xB3877CF6E50F2E42};
inline Ir77GUID const GUIDIIr77Camera{(static_cast<unsigned __int128>(0xBBFC4C525BD04207) << 64) | 0x80A4B9735BBB388F};
inline Ir77GUID const GUIDIIr77Material{(static_cast<unsigned __int128>(0x08C4E5614DDE4682) << 64) | 0x9E00CC5509F3F1C1};
inline Ir77GUID const GUIDIIr77Texture{(static_cast<unsigned __int128>(0x6174D72325344C0C) << 64) | 0x9874315CD8843C2A};
inline Ir77GUID const GUIDIIr77Animation{(static_cast<unsigned __int128>(0x7CDFF1FB4CDE4616) << 64) | 0xB9C19437F8D1E740};

class IDIIr77Scene : public IIr77Dictionary, public std::enable_shared_from_this<IDIIr77Scene> {
   public:
    IDIIr77Scene() {
        m_enlisted = std::chrono::steady_clock::now();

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
        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> EnlistedUuid(Ir77GUID& uid) const {
        uid = m_enlisted_uuid;
        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> EnlistedChrono(std::chrono::steady_clock::time_point& t) const {
        t = m_enlisted;
        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> Delist(std::shared_ptr<IIr77Return const>& condition) {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Operand has been invalidated.");

        m_valid = false;

        m_invalidation_condition = condition;

        m_delisted = std::chrono::steady_clock::now();

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> DelistedChrono(std::chrono::steady_clock::time_point& t, std::shared_ptr<IIr77Return const>& condition) const {
        t = m_delisted;

        condition = m_invalidation_condition;

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> SetSender(std::shared_ptr<IIr77Enlisted const>& sender) {
        m_sender = sender;

        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> GetSender(std::shared_ptr<IIr77Enlisted const>& sender) const {
        sender = m_sender;

        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> SetSenderMsg(std::string const& msg) {
        m_message = msg;

        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> GetSenderMsg(std::string& msg) const {
        msg = m_message;

        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> MemberUuid(std::shared_ptr<IIr77GUID const>& uid) const {
        seat_shared_uuid<&GUIDIIr77Scene>(uid);
        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> CollectionUuid(std::shared_ptr<IIr77GUID const>& uid) const {
        seat_shared_uuid<&GUIDIIr77Scene>(uid);
        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    Ir77GUID QueryInterface(Ir77GUID iid, std::shared_ptr<void>& obj) {
        if (iid == GUIDIIr77Enlisted)
            obj = std::shared_ptr<IIr77Enlisted>(shared_from_this(), static_cast<IIr77Enlisted*>(this));

        else if (iid == GUIDIIr77Dictionary)
            obj = std::shared_ptr<IIr77Dictionary>(shared_from_this(), static_cast<IIr77Dictionary*>(this));

        else if (iid == GUIDIIr77Scene)
            obj = std::shared_ptr<IDIIr77Scene>(shared_from_this(), static_cast<IDIIr77Scene*>(this));

        else
            return GUIDQueryFailed;

        return GUIDQuerySucceeded;
    }

    // ── IIr77Dictionary ──────────────────────────────────────────
   public:
    IIr77GUID const* Collection() const { return const_cast<IIr77GUID*>(static_cast<IIr77GUID const*>(&GUIDIIr77Scene)); }

    // the GUID registered under a name -- throws std::out_of_range when the name isn't in this dictionary
    IIr77GUID const* Member(std::string const& member) const {
        auto found = m_index.find(member);

        if (found == m_index.end()) throw std::out_of_range{"IDIIr77Scene: unknown member '" + member + "'"};

        return found->second;
    }

    std::map<std::string, IIr77GUID const*> const& Index() const { return m_index; }

    // the name a GUID is registered under -- throws std::out_of_range when the GUID isn't in this dictionary
    std::string const& Name(IIr77GUID const& uid) const {
        for (auto const& [name, member] : m_index)
            if (*member == uid) return name;

        std::string str{};
        uid.ToString(str);
        throw std::out_of_range{"IDIIr77Scene: unknown GUID " + str};
    }

    // ── Data ─────────────────────────────────────────────────────
   private:
    Ir77GUID m_enlisted_uuid{};

    std::chrono::steady_clock::time_point m_enlisted{};

    std::chrono::steady_clock::time_point m_delisted{};

    std::shared_ptr<IIr77Enlisted const> m_sender{nullptr};

    std::string m_message{""};

    bool m_valid{true};

    std::shared_ptr<IIr77Return const> m_invalidation_condition{nullptr};

    // same order as the declarations above
    std::map<std::string, IIr77GUID const*> m_index{
        {"GUIDIIr77Scene", &GUIDIIr77Scene},     {"GUIDIIr77World", &GUIDIIr77World},         {"GUIDIIr77Model", &GUIDIIr77Model},
        {"GUIDIIr77View", &GUIDIIr77View},       {"GUIDIIr77Lighting", &GUIDIIr77Lighting},   {"GUIDIIr77Mesh", &GUIDIIr77Mesh},
        {"GUIDIIr77Light", &GUIDIIr77Light},     {"GUIDIIr77Camera", &GUIDIIr77Camera},       {"GUIDIIr77Material", &GUIDIIr77Material},
        {"GUIDIIr77Texture", &GUIDIIr77Texture}, {"GUIDIIr77Animation", &GUIDIIr77Animation}, {"GUIDIIr77Edit", &GUIDIIr77Edit},
        {"GUIDIIr77Graph", &GUIDIIr77Graph},     {"GUIDIIr77Gizmo", &GUIDIIr77Gizmo},
    };
};

}  // namespace NSIr77Scene

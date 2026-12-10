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
inline Ir77GUID const GUIDIr77Scene{(static_cast<unsigned __int128>(0xABADFC86518E2664) << 64) | 0x09813BE0211A4D9E};

// ---- runtime -- World coordinates its peers ---------------------------------------------------------------------------------------------------
inline Ir77GUID const GUIDIr77World{(static_cast<unsigned __int128>(0xB2C287207629458B) << 64) | 0x8FB543760880BF14};
inline Ir77GUID const GUIDIr77Model{(static_cast<unsigned __int128>(0x214622AB495F49C9) << 64) | 0xB2E7CEBE871BBDB2};
inline Ir77GUID const GUIDIr77View{(static_cast<unsigned __int128>(0xDB0295AA008F4AFA) << 64) | 0xB14303650463980E};
inline Ir77GUID const GUIDIr77Lighting{(static_cast<unsigned __int128>(0x30EB0DAA1AE74DF4) << 64) | 0x9440C32959BBA05C};
inline Ir77GUID const GUIDIr77Graph{(static_cast<unsigned __int128>(0x69980895F021BDD3) << 64) | 0x704941C99744887F};
inline Ir77GUID const GUIDIr77Edit{(static_cast<unsigned __int128>(0x8388B63699268C38) << 64) | 0x0AC3AE94CD622EEC};
inline Ir77GUID const GUIDIr77Gizmo{(static_cast<unsigned __int128>(0xD0A7C74E7A7E1B71) << 64) | 0x0B1F441F226205BC};

// ---- glTF loader --------------------------------------------------------------------------------------------------------------------------------
inline Ir77GUID const GUIDIr77Mesh{(static_cast<unsigned __int128>(0xAA985F8A3BBE5CF8) << 64) | 0x86C82E36A2794449};
inline Ir77GUID const GUIDIr77Light{(static_cast<unsigned __int128>(0xBA8D1AFF87F08A38) << 64) | 0xF52443CBE3004579};
inline Ir77GUID const GUIDIr77Camera{(static_cast<unsigned __int128>(0x867F03C5567DCAA8) << 64) | 0xE1523D005DA94CC5};
inline Ir77GUID const GUIDIr77Material{(static_cast<unsigned __int128>(0xB4B44680572EAF34) << 64) | 0xA469FA6D6BED42A3};
inline Ir77GUID const GUIDIr77Texture{(static_cast<unsigned __int128>(0xA56A2ADD87F936E3) << 64) | 0x5BCB739B8AE04133};
inline Ir77GUID const GUIDIr77Animation{(static_cast<unsigned __int128>(0xA9EDD8CFC6758898) << 64) | 0x6DD8FB91B8C945AF};

class IDIr77Scene : public IIr77Dictionary, public std::enable_shared_from_this<IDIr77Scene> {
   public:
    IDIr77Scene() {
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
        seat_shared_uuid<&GUIDIr77Scene>(uid);
        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> CollectionUuid(std::shared_ptr<IIr77GUID const>& uid) const {
        seat_shared_uuid<&GUIDIr77Scene>(uid);
        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    Ir77GUID QueryInterface(Ir77GUID iid, std::shared_ptr<void>& obj) {
        if (iid == GUIDIIr77Enlisted)
            obj = std::shared_ptr<IIr77Enlisted>(shared_from_this(), static_cast<IIr77Enlisted*>(this));

        else if (iid == GUIDIIr77Dictionary)
            obj = std::shared_ptr<IIr77Dictionary>(shared_from_this(), static_cast<IIr77Dictionary*>(this));

        else if (iid == GUIDIr77Scene)
            obj = std::shared_ptr<IDIr77Scene>(shared_from_this(), static_cast<IDIr77Scene*>(this));

        else
            return GUIDQueryFailed;

        return GUIDQuerySucceeded;
    }

    // ── IIr77Dictionary ──────────────────────────────────────────
   public:
    IIr77GUID const* Collection() const { return const_cast<IIr77GUID*>(static_cast<IIr77GUID const*>(&GUIDIr77Scene)); }

    // the GUID registered under a name -- throws std::out_of_range when the name isn't in this dictionary
    IIr77GUID const* Member(std::string const& member) const {
        auto found = m_index.find(member);

        if (found == m_index.end()) throw std::out_of_range{"IDIr77Scene: unknown member '" + member + "'"};

        return found->second;
    }

    std::map<std::string, IIr77GUID const*> const& Index() const { return m_index; }

    // the name a GUID is registered under -- throws std::out_of_range when the GUID isn't in this dictionary
    std::string const& Name(IIr77GUID const& uid) const {
        for (auto const& [name, member] : m_index)
            if (*member == uid) return name;

        std::string str{};
        uid.ToString(str);
        throw std::out_of_range{"IDIr77Scene: unknown GUID " + str};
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
        {"GUIDIr77Scene", &GUIDIr77Scene},     {"GUIDIr77World", &GUIDIr77World},         {"GUIDIr77Model", &GUIDIr77Model},
        {"GUIDIr77View", &GUIDIr77View},       {"GUIDIr77Lighting", &GUIDIr77Lighting},   {"GUIDIr77Mesh", &GUIDIr77Mesh},
        {"GUIDIr77Light", &GUIDIr77Light},     {"GUIDIr77Camera", &GUIDIr77Camera},       {"GUIDIr77Material", &GUIDIr77Material},
        {"GUIDIr77Texture", &GUIDIr77Texture}, {"GUIDIr77Animation", &GUIDIr77Animation}, {"GUIDIr77Edit", &GUIDIr77Edit},
        {"GUIDIr77Graph", &GUIDIr77Graph},     {"GUIDIr77Gizmo", &GUIDIr77Gizmo},
    };
};

}  // namespace NSIr77Scene

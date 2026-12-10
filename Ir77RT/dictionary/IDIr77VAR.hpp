#pragma once

#include <chrono>
#include <memory>
#include <stdexcept>
#include <string>

#include "IDIIr77MPVM.hpp"

#include "../interface/IIr77GUID.hpp"
#include "../interface/IIr77Dictionary.hpp"
#include "../interface/IIr77Enlisted.hpp"
#include "../interface/IIr77Return.hpp"

#include "../runtime/Ir77GUID.hpp"
#include "../runtime/Ir77Return.hpp"

namespace NSIr77RT {

inline Ir77GUID const GUIDIr77VAR{(static_cast<unsigned __int128>(0x4246FB3759FB46A8) << 64) | 0x823643D14E94F739};

inline Ir77GUID const GUIDOPIr77Object{(static_cast<unsigned __int128>(0xAE4843DA213445B7) << 64) | 0x96ADAE8728A8ED2D};
inline Ir77GUID const GUIDOPIr77UUID{(static_cast<unsigned __int128>(0x1F3F278D6CE142B6) << 64) | 0x8B5FE81AFE3E5C81};
inline Ir77GUID const GUIDOPIr77Boolean{(static_cast<unsigned __int128>(0xFFD69F47A97F4198) << 64) | 0xBC00743F174E0C89};
inline Ir77GUID const GUIDOPIr77Char{(static_cast<unsigned __int128>(0x7E402B3B4D604CA7) << 64) | 0xB6CF95231172A30D};
inline Ir77GUID const GUIDOPIr77WChar{(static_cast<unsigned __int128>(0x812949DDD7CD438B) << 64) | 0xB14157ACB54C9465};
inline Ir77GUID const GUIDOPIr77String{(static_cast<unsigned __int128>(0xDEE8C34EC51E43EF) << 64) | 0xBDE6CD7E9B07EF33};
inline Ir77GUID const GUIDOPIr77WString{(static_cast<unsigned __int128>(0x57F48E7932734BE3) << 64) | 0xA2EE2523B20088DD};
inline Ir77GUID const GUIDOPIr77UInt8{(static_cast<unsigned __int128>(0x0360D10E742C4BAB) << 64) | 0xBF14A494FF044440};
inline Ir77GUID const GUIDOPIr77UInt16{(static_cast<unsigned __int128>(0x3763A1D0BA9F4D23) << 64) | 0xB9FC6CDCB7EE7D46};
inline Ir77GUID const GUIDOPIr77UInt32{(static_cast<unsigned __int128>(0x13A2A2C3C66746E1) << 64) | 0x84A4CE836CC2481C};
inline Ir77GUID const GUIDOPIr77UInt64{(static_cast<unsigned __int128>(0x5E3EE09600A74487) << 64) | 0x91077D0A4A59EEB0};
inline Ir77GUID const GUIDOPIr77Int16{(static_cast<unsigned __int128>(0x8810B86F741A4359) << 64) | 0x9D85BA3C580EEABB};
inline Ir77GUID const GUIDOPIr77Int32{(static_cast<unsigned __int128>(0xE70909DDB79D4B9E) << 64) | 0x97A6B9B4B58294F2};
inline Ir77GUID const GUIDOPIr77Int64{(static_cast<unsigned __int128>(0x57A92FCDA01944B0) << 64) | 0x9D4F7F899A1FD31E};
inline Ir77GUID const GUIDOPIr77F32{(static_cast<unsigned __int128>(0x6453751EABF54F50) << 64) | 0xAACD1C43351A7EFA};
inline Ir77GUID const GUIDOPIr77F64{(static_cast<unsigned __int128>(0x52DE133BC53F41FB) << 64) | 0xBC462E25B8C96653};
inline Ir77GUID const GUIDOPIr77F128{(static_cast<unsigned __int128>(0xE27CB0FA4CE643DF) << 64) | 0xBDDB318B5C4E193C};
inline Ir77GUID const GUIDOPIr77Data{(static_cast<unsigned __int128>(0xB8B214482DEB4A57) << 64) | 0x9F79E47D7EB063FC};
inline Ir77GUID const GUIDOPIr77TimePoint{(static_cast<unsigned __int128>(0xACAE74B3D12E4519) << 64) | 0xB12B0460C783CDB6};
inline Ir77GUID const GUIDOPIr77System{(static_cast<unsigned __int128>(0x05F2EA48E07944A2) << 64) | 0xA984D85934D43D49};
inline Ir77GUID const GUIDOPIr77Tag{(static_cast<unsigned __int128>(0x511036B02ED54516) << 64) | 0x8758C6B605071CF8};
inline Ir77GUID const GUIDOPIr77TaggedObject{(static_cast<unsigned __int128>(0xa25e2a20c1f84ca8) << 64) | 0xbe86cf7d5415352b};
inline Ir77GUID const GUIDOPIr77TaggedEnlisted{(static_cast<unsigned __int128>(0x7AAC17CE9D754275) << 64) | 0xB3D4A78D27C06B76};
inline Ir77GUID const GUIDOPIr77CollectObject{(static_cast<unsigned __int128>(0x8e8b165602ce4e8c) << 64) | 0xb14460f001bc7631};
inline Ir77GUID const GUIDOPIr77CollectEnlisted{(static_cast<unsigned __int128>(0xA159C8C40E374037) << 64) | 0x8D6F5718B1F2AC31};
inline Ir77GUID const GUIDOPIr77RetVar{(static_cast<unsigned __int128>(0x436FD47728ED4A97) << 64) | 0x80D34DCDCA5A5CC0};

class IDIr77VAR : public IIr77Dictionary, public std::enable_shared_from_this<IDIr77VAR> {
   public:
    IDIr77VAR() {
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
        seat_shared_uuid<&GUIDIr77VAR>(uid);
        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> CollectionUuid(std::shared_ptr<IIr77GUID const>& uid) const {
        seat_shared_uuid<&GUIDIr77VAR>(uid);
        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    Ir77GUID QueryInterface(Ir77GUID iid, std::shared_ptr<void>& obj) {
        if (iid == GUIDIIr77Enlisted)
            obj = std::shared_ptr<IIr77Enlisted>(shared_from_this(), static_cast<IIr77Enlisted*>(this));

        else if (iid == GUIDIIr77Dictionary)
            obj = std::shared_ptr<IIr77Dictionary>(shared_from_this(), static_cast<IIr77Dictionary*>(this));

        else if (iid == GUIDIr77VAR)
            obj = std::shared_ptr<IDIr77VAR>(shared_from_this(), static_cast<IDIr77VAR*>(this));

        else
            return GUIDQueryFailed;

        return GUIDQuerySucceeded;
    }

    // ── IIr77Dictionary ──────────────────────────────────────────
   public:
    IIr77GUID const* Collection() const { return const_cast<IIr77GUID*>(static_cast<IIr77GUID const*>(&GUIDIr77VAR)); }

    // the GUID registered under a name -- throws std::out_of_range when the name isn't in this dictionary
    IIr77GUID const* Member(std::string const& member) const {
        auto found = m_index.find(member);

        if (found == m_index.end()) throw std::out_of_range{"IDIr77VAR: unknown member '" + member + "'"};

        return found->second;
    }

    std::map<std::string, IIr77GUID const*> const& Index() const { return m_index; }

    // the name a GUID is registered under -- throws std::out_of_range when the GUID isn't in this dictionary
    std::string const& Name(IIr77GUID const& uid) const {
        for (auto const& [name, member] : m_index)
            if (*member == uid) return name;

        std::string str{};
        uid.ToString(str);
        throw std::out_of_range{"IDIr77VAR: unknown GUID " + str};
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

    std::map<std::string, IIr77GUID const*> m_index{
        {"GUIDIr77VAR", &GUIDIr77VAR},
        {"GUIDOPIr77Object", &GUIDOPIr77Object},
        {"GUIDOPIr77UUID", &GUIDOPIr77UUID},
        {"GUIDOPIr77Boolean", &GUIDOPIr77Boolean},
        {"GUIDOPIr77Char", &GUIDOPIr77Char},
        {"GUIDOPIr77WChar", &GUIDOPIr77WChar},
        {"GUIDOPIr77String", &GUIDOPIr77String},
        {"GUIDOPIr77UInt8", &GUIDOPIr77UInt8},
        {"GUIDOPIr77UInt16", &GUIDOPIr77UInt16},
        {"GUIDOPIr77UInt32", &GUIDOPIr77UInt32},
        {"GUIDOPIr77UInt64", &GUIDOPIr77UInt64},
        {"GUIDOPIr77Int16", &GUIDOPIr77Int16},
        {"GUIDOPIr77Int32", &GUIDOPIr77Int32},
        {"GUIDOPIr77Int64", &GUIDOPIr77Int64},
        {"GUIDOPIr77F32", &GUIDOPIr77F32},
        {"GUIDOPIr77F64", &GUIDOPIr77F64},
        {"GUIDOPIr77F128", &GUIDOPIr77F128},
        {"GUIDOPIr77Tag", &GUIDOPIr77Tag},
        {"GUIDOPIr77TaggedObject", &GUIDOPIr77TaggedObject},
        {"GUIDOPIr77TaggedEnlisted", &GUIDOPIr77TaggedEnlisted},
        {"GUIDOPIr77CollectObject", &GUIDOPIr77CollectObject},
        {"GUIDOPIr77CollectEnlisted", &GUIDOPIr77CollectEnlisted},
        {"GUIDOPIr77System", &GUIDOPIr77System},
        {"GUIDOPIr77RetVar", &GUIDOPIr77RetVar},
    };
};

}  // namespace NSIr77RT

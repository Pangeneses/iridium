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

namespace NSIr77PeregrineV {

// Server Interfaces
inline Ir77GUID const GUIDIIr77PeregrineV{(static_cast<unsigned __int128>(0xA67D31AC1DDF4A7E) << 64) | 0xB628CE2A9641A8A2};

inline Ir77GUID const GUIDIIr77PVInit{(static_cast<unsigned __int128>(0xB50E92E5971B4B7D) << 64) | 0x9EDAA232CC7A49F2};
inline Ir77GUID const GUIDIIr77PVInstance{(static_cast<unsigned __int128>(0xB1136C9B855A803E) << 64) | 0x7A5E662149F03242};
inline Ir77GUID const GUIDIIr77PVDevice{(static_cast<unsigned __int128>(0xE29226960D283AA0) << 64) | 0x55C041024DC6C909};
inline Ir77GUID const GUIDIIr77PVSwapchain{(static_cast<unsigned __int128>(0x798E5BB1B58EC0BE) << 64) | 0xA69DFA5475A9111A};
inline Ir77GUID const GUIDIIr77PVRenderPass{(static_cast<unsigned __int128>(0xE66F8BE0C5FC877E) << 64) | 0x880D9BEBB37CD1A7};
inline Ir77GUID const GUIDIIr77PVOverlay{(static_cast<unsigned __int128>(0x5D4F5B76C7174A65) << 64) | 0xAA00D922518E8572};
inline Ir77GUID const GUIDIIr77PVBuffer{(static_cast<unsigned __int128>(0xA665143705AD4866) << 64) | 0xB09007114EB3F257};
inline Ir77GUID const GUIDIIr77PVCompute{(static_cast<unsigned __int128>(0x4CF567680DCB4A88) << 64) | 0x9A25F925F2778211};
inline Ir77GUID const GUIDIIr77PVDescriptorSet{(static_cast<unsigned __int128>(0xC7EFCD677B114AC8) << 64) | 0x9EF48FEFF8B288F8};
inline Ir77GUID const GUIDIIr77PVLayout{(static_cast<unsigned __int128>(0xF1FC7315669F4091) << 64) | 0x8DC0297D45CD38CD};
inline Ir77GUID const GUIDIIr77PVPipeline{(static_cast<unsigned __int128>(0xB10BE474EAC70D1A) << 64) | 0xFEFDBF8EA6C37F9D};
inline Ir77GUID const GUIDIIr77PVPipelineCache{(static_cast<unsigned __int128>(0xA299C54C906948DC) << 64) | 0x952ECFA401376D92};
inline Ir77GUID const GUIDIIr77PVPipelineCPT{(static_cast<unsigned __int128>(0x46C20AB047F94AE2) << 64) | 0x9A1201B0DEE5A384};
inline Ir77GUID const GUIDIIr77PVCmdBuffer{(static_cast<unsigned __int128>(0xF71D19D109D2114D) << 64) | 0x1186ADBD29983077};
inline Ir77GUID const GUIDIIr77PVTransfer{(static_cast<unsigned __int128>(0xF2EB13C0DE42440D) << 64) | 0xA4C63B730CE9408A};
inline Ir77GUID const GUIDIIr77PVTexture{(static_cast<unsigned __int128>(0x3748583BB9C81720) << 64) | 0x08ACB330BEBFAC4F};
inline Ir77GUID const GUIDIIr77PVShader{(static_cast<unsigned __int128>(0xF4D60A74F19932D3) << 64) | 0xBEADFF0A12D9F258};
inline Ir77GUID const GUIDIIr77PVMaterial{(static_cast<unsigned __int128>(0x033C555AF2E0ABF5) << 64) | 0x1EF45C1405FEA446};
inline Ir77GUID const GUIDIIr77PVGeometry{(static_cast<unsigned __int128>(0xED2CD3736BC44EA5) << 64) | 0x96C0F6529F271508};
inline Ir77GUID const GUIDIIr77PVAcceleration{(static_cast<unsigned __int128>(0x0EB276772F434013) << 64) | 0x296E56C9E75074A8};
inline Ir77GUID const GUIDIIr77PVWorld{(static_cast<unsigned __int128>(0xE56137519E43451D) << 64) | 0xA7CFA60C5581EE80};
inline Ir77GUID const GUIDIIr77PVPaint{(static_cast<unsigned __int128>(0x3B1F109C15C24A2D) << 64) | 0x8D13DF17E5848FD2};
inline Ir77GUID const GUIDIIr77PVCEF{(static_cast<unsigned __int128>(0x50C4C87A4D8A41B5) << 64) | 0xA1481E8D50E5DA94};

class IDIIr77PeregrineV : public IIr77Dictionary, public std::enable_shared_from_this<IDIIr77PeregrineV> {
   public:
    IDIIr77PeregrineV() {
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
        seat_shared_uuid<&GUIDIIr77PeregrineV>(uid);
        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> CollectionUuid(std::shared_ptr<IIr77GUID const>& uid) const {
        seat_shared_uuid<&GUIDIIr77PeregrineV>(uid);
        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    Ir77GUID QueryInterface(Ir77GUID iid, std::shared_ptr<void>& obj) {
        if (iid == GUIDIIr77Enlisted)
            obj = std::shared_ptr<IIr77Enlisted>(shared_from_this(), static_cast<IIr77Enlisted*>(this));

        else if (iid == GUIDIIr77Dictionary)
            obj = std::shared_ptr<IIr77Dictionary>(shared_from_this(), static_cast<IIr77Dictionary*>(this));

        else if (iid == GUIDIIr77PeregrineV)
            obj = std::shared_ptr<IDIIr77PeregrineV>(shared_from_this(), static_cast<IDIIr77PeregrineV*>(this));

        else
            return GUIDQueryFailed;

        return GUIDQuerySucceeded;
    }

    // ── IIr77Dictionary ──────────────────────────────────────────
   public:
    IIr77GUID const* Collection() const { return const_cast<IIr77GUID*>(static_cast<IIr77GUID const*>(&GUIDIIr77PeregrineV)); }

    // the GUID registered under a name -- throws std::out_of_range when the name isn't in this dictionary
    IIr77GUID const* Member(std::string const& member) const {
        auto found = m_index.find(member);

        if (found == m_index.end()) throw std::out_of_range{"IDIIr77PeregrineV: unknown member '" + member + "'"};

        return found->second;
    }

    std::map<std::string, IIr77GUID const*> const& Index() const { return m_index; }

    // the name a GUID is registered under -- throws std::out_of_range when the GUID isn't in this dictionary
    std::string const& Name(IIr77GUID const& uid) const {
        for (auto const& [name, member] : m_index)
            if (*member == uid) return name;

        std::string str{};
        uid.ToString(str);
        throw std::out_of_range{"IDIIr77PeregrineV: unknown GUID " + str};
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
        // Root
        {"GUIDIIr77PeregrineV", &GUIDIIr77PeregrineV},

        // Core Vulkan Objects
        {"GUIDIIr77PVInstance", &GUIDIIr77PVInstance},
        {"GUIDIIr77PVDevice", &GUIDIIr77PVDevice},
        {"GUIDIIr77PVSwapchain", &GUIDIIr77PVSwapchain},
        {"GUIDIIr77PVRenderPass", &GUIDIIr77PVRenderPass},
        {"GUIDIIr77PVOverlay", &GUIDIIr77PVOverlay},

        // Resources
        {"GUIDIIr77PVBuffer", &GUIDIIr77PVBuffer},
        {"GUIDIIr77PVTransfer", &GUIDIIr77PVTransfer},
        {"GUIDIIr77PVTexture", &GUIDIIr77PVTexture},
        {"GUIDIIr77PVShader", &GUIDIIr77PVShader},
        {"GUIDIIr77PVMaterial", &GUIDIIr77PVMaterial},
        {"GUIDIIr77PVGeometry", &GUIDIIr77PVGeometry},
        {"GUIDIIr77PVAcceleration", &GUIDIIr77PVAcceleration},
        {"GUIDIIr77PVWorld", &GUIDIIr77PVWorld},

        // Compute
        {"GUIDIIr77PVCompute", &GUIDIIr77PVCompute},

        // Descriptor/Layout
        {"GUIDIIr77PVDescriptorSet", &GUIDIIr77PVDescriptorSet},
        {"GUIDIIr77PVLayout", &GUIDIIr77PVLayout},

        // Pipelines
        {"GUIDIIr77PVPipeline", &GUIDIIr77PVPipeline},
        {"GUIDIIr77PVPipelineCache", &GUIDIIr77PVPipelineCache},
        {"GUIDIIr77PVPipelineCPT", &GUIDIIr77PVPipelineCPT},

        // Command Recording
        {"GUIDIIr77PVCmdBuffer", &GUIDIIr77PVCmdBuffer},

        {"GUIDIIr77PVInit", &GUIDIIr77PVInit},
        {"GUIDIIr77PVPaint", &GUIDIIr77PVPaint},
        {"GUIDIIr77PVCEF", &GUIDIIr77PVCEF},
    };
};

}  // namespace NSIr77PeregrineV

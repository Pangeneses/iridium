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
class Ir77SysID : public Ir77Operand, public std::enable_shared_from_this<Ir77SysID>, public Ir77ValueOps<Ir77SysID, Ir77Tag, &GUIDOPIr77Tag> {
   public:
    Ir77SysID() {}

   public:
    std::shared_ptr<IIr77Return const> EnlistedAs(std::shared_ptr<IIr77GUID const>& uid) const {
        seat_shared_uuid<&GUIDIIr77Operand>(uid);

        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> MemberUuid(std::shared_ptr<IIr77GUID const>& uid) const {
        seat_shared_uuid<&GUIDOPIr77SysID>(uid);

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

        else if (iid == GUIDOPIr77SysID)
            obj = std::shared_ptr<Ir77SysID>(shared_from_this(), static_cast<Ir77SysID*>(this));

        else
            return GUIDQueryFailed;

        return GUIDQuerySucceeded;
    }

   protected:
    // ID_VALUE holds this operand's own value as Ir77Tag; ID_RETURN takes any result (a Boolean from a compare)
    Ir77Layout const& Slots() const {
        static Ir77Layout const layout{{ID_VALUE, {GUIDOPIr77Tag}}, {ID_RETURN, {GUIDIIr77Enlisted}}};
        return layout;
    }

   public:
    // Equal and Not compare by this -- a tag is its uid and its path together
    static std::pair<Ir77GUID, std::string> CompareKey(Ir77Tag::type const& value) { return {value.uid, value.path}; }

   private:
    std::shared_ptr<IIr77Patch> m_patch{nullptr};

    mutable std::mutex g_persist_mutex;
};

}  // namespace NSIr77TBasic

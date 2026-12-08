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
#include "../../Ir77RT/dictionary/IDIIr77MPVM.hpp"

using namespace NSIr77RT;

namespace NSIr77TBasic {
class Ir77CHRONO : public Ir77Operand, public std::enable_shared_from_this<Ir77CHRONO>, public Ir77OrderOps<Ir77CHRONO, Ir77TimePoint, &GUIDOPIr77TimePoint> {
   public:
    Ir77CHRONO() {}

   public:
    std::shared_ptr<IIr77Return const> EnlistedAs(std::shared_ptr<IIr77GUID const>& uid) const {
        seat_shared_uuid<&GUIDIIr77Operand>(uid);

        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> MemberUuid(std::shared_ptr<IIr77GUID const>& uid) const {
        seat_shared_uuid<&GUIDOPIr77CHRONO>(uid);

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

        else if (iid == GUIDOPIr77CHRONO)
            obj = std::shared_ptr<Ir77CHRONO>(shared_from_this(), static_cast<Ir77CHRONO*>(this));

        else
            return GUIDQueryFailed;

        return GUIDQuerySucceeded;
    }

   protected:
    // ID_VALUE holds this operand's own value as Ir77TimePoint; ID_RETURN takes any result (a Boolean from a compare)
    Ir77Layout const& Slots() const {
        static Ir77Layout const layout{{ID_VALUE, {GUIDOPIr77TimePoint}}, {ID_RETURN, {GUIDIIr77Enlisted}}};
        return layout;
    }

   public:
    static std::shared_ptr<IIr77Return const> Current(std::shared_ptr<IIr77Operand> const& lhs, std::shared_ptr<IIr77Operand const> const& rhs) {
        auto tp = std::make_shared<Ir77VAR<Ir77TimePoint>>();

        tp->Set(std::chrono::system_clock::now());

        auto tp_immutable = std::shared_ptr<IIr77Enlisted const>(tp);

        return lhs->SetIndexed(ID_VALUE, tp_immutable);
    }

   private:
    std::shared_ptr<IIr77Patch> m_patch{nullptr};

    std::mutex g_persist_mutex;
};

}  // namespace NSIr77TBasic

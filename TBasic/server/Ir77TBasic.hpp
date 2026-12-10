#pragma once

#include <condition_variable>
#include <deque>
#include <exception>
#include <memory>
#include <mutex>
#include <thread>
#include <vector>

#include "../../Ir77RT/dictionary/IDIIr77MPVM.hpp"

#include "../dictionary/IDOPIr77TBASIC.hpp"
#include "../dictionary/IDOCIr77TBASIC.hpp"
#include "../dictionary/IDIr77TBASIC.hpp"

#include "../../Ir77RT/interface/IIr77GUID.hpp"
#include "../../Ir77RT/interface/IIr77Enlisted.hpp"
#include "../../Ir77RT/interface/IIr77Patch.hpp"
#include "../../Ir77RT/interface/IIr77Dispatch.hpp"
#include "../../Ir77RT/interface/IIr77Operand.hpp"
#include "../../Ir77RT/interface/IIr77Return.hpp"
#include "../../Ir77RT/interface/IIr77Stack.hpp"
#include "../../Ir77RT/interface/IIr77Json.hpp"

#include "../../Ir77RT/runtime/Ir77Enlisted.hpp"
#include "../../Ir77RT/runtime/Ir77Patch.hpp"
#include "../../Ir77RT/runtime/Ir77Stack.hpp"
#include "../../Ir77RT/runtime/Ir77Json.hpp"

#include "../operand/Ir77AlphaNumeric.hpp"
#include "../operand/Ir77CHRONO.hpp"
#include "../operand/Ir77Hex.hpp"
#include "../operand/Ir77HHMMSS.hpp"
#include "../operand/Ir77MaxPath.hpp"
#include "../operand/Ir77MMDDYYYY.hpp"
#include "../operand/Ir77MMM.hpp"
#include "../operand/Ir77Numeric.hpp"
#include "../operand/Ir77SysID.hpp"
#include "../operand/Ir77TextBlobA.hpp"
#include "../operand/Ir77TextBlobW.hpp"
#include "../operand/Ir77UID.hpp"

using namespace NSIr77RT;
// using namespace NSIr77REDOS;

namespace NSIr77TBasic {
class Ir77TBasic : public Ir77Enlisted, public IIr77Dispatch, public std::enable_shared_from_this<Ir77TBasic> {
   public:
    Ir77TBasic() {
        m_patch = std::make_shared<Ir77Patch>();

        m_operands_dictionary = std::make_shared<IDOPIr77TBASIC>();

        m_opcodes_dictionary = std::make_shared<IDOCIr7TBASIC>();

        // every operand/opcode pair this server runs -- the operand's static function is the implementation
        m_patch->AddOperation({GUIDOPIr77AlphaNumeric, GUIDOCIr77Assign}, &Ir77AlphaNumeric::Assign);
        m_patch->AddOperation({GUIDOPIr77AlphaNumeric, GUIDOCIr77Get}, &Ir77AlphaNumeric::Get);
        m_patch->AddOperation({GUIDOPIr77AlphaNumeric, GUIDOCIr77Equal}, &Ir77AlphaNumeric::Equal);
        m_patch->AddOperation({GUIDOPIr77AlphaNumeric, GUIDOCIr77Not}, &Ir77AlphaNumeric::Not);

        m_patch->AddOperation({GUIDOPIr77Numeric, GUIDOCIr77Assign}, &Ir77Numeric::Assign);
        m_patch->AddOperation({GUIDOPIr77Numeric, GUIDOCIr77Get}, &Ir77Numeric::Get);
        m_patch->AddOperation({GUIDOPIr77Numeric, GUIDOCIr77Equal}, &Ir77Numeric::Equal);
        m_patch->AddOperation({GUIDOPIr77Numeric, GUIDOCIr77Not}, &Ir77Numeric::Not);
        m_patch->AddOperation({GUIDOPIr77Numeric, GUIDOCIr77Lesser}, &Ir77Numeric::Lesser);
        m_patch->AddOperation({GUIDOPIr77Numeric, GUIDOCIr77Greater}, &Ir77Numeric::Greater);

        m_patch->AddOperation({GUIDOPIr77UID, GUIDOCIr77Assign}, &Ir77UID::Assign);
        m_patch->AddOperation({GUIDOPIr77UID, GUIDOCIr77Get}, &Ir77UID::Get);
        m_patch->AddOperation({GUIDOPIr77UID, GUIDOCIr77Equal}, &Ir77UID::Equal);
        m_patch->AddOperation({GUIDOPIr77UID, GUIDOCIr77Not}, &Ir77UID::Not);
        m_patch->AddOperation({GUIDOPIr77UID, GUIDOCIr77Lesser}, &Ir77UID::Lesser);
        m_patch->AddOperation({GUIDOPIr77UID, GUIDOCIr77Greater}, &Ir77UID::Greater);
        m_patch->AddOperation({GUIDOPIr77UID, GUIDOCIr77Generate}, &Ir77UID::Generate);

        m_patch->AddOperation({GUIDOPIr77MMM, GUIDOCIr77Assign}, &Ir77MMM::Assign);
        m_patch->AddOperation({GUIDOPIr77MMM, GUIDOCIr77Get}, &Ir77MMM::Get);
        m_patch->AddOperation({GUIDOPIr77MMM, GUIDOCIr77Equal}, &Ir77MMM::Equal);
        m_patch->AddOperation({GUIDOPIr77MMM, GUIDOCIr77Not}, &Ir77MMM::Not);
        m_patch->AddOperation({GUIDOPIr77MMM, GUIDOCIr77Lesser}, &Ir77MMM::Lesser);
        m_patch->AddOperation({GUIDOPIr77MMM, GUIDOCIr77Greater}, &Ir77MMM::Greater);

        m_patch->AddOperation({GUIDOPIr77CHRONO, GUIDOCIr77Assign}, &Ir77CHRONO::Assign);
        m_patch->AddOperation({GUIDOPIr77CHRONO, GUIDOCIr77Get}, &Ir77CHRONO::Get);
        m_patch->AddOperation({GUIDOPIr77CHRONO, GUIDOCIr77Equal}, &Ir77CHRONO::Equal);
        m_patch->AddOperation({GUIDOPIr77CHRONO, GUIDOCIr77Not}, &Ir77CHRONO::Not);
        m_patch->AddOperation({GUIDOPIr77CHRONO, GUIDOCIr77Lesser}, &Ir77CHRONO::Lesser);
        m_patch->AddOperation({GUIDOPIr77CHRONO, GUIDOCIr77Greater}, &Ir77CHRONO::Greater);
        m_patch->AddOperation({GUIDOPIr77CHRONO, GUIDOCIr77Current}, &Ir77CHRONO::Current);

        m_patch->AddOperation({GUIDOPIr77MMDDYYYY, GUIDOCIr77Assign}, &Ir77MMDDYYYY::Assign);
        m_patch->AddOperation({GUIDOPIr77MMDDYYYY, GUIDOCIr77Get}, &Ir77MMDDYYYY::Get);
        m_patch->AddOperation({GUIDOPIr77MMDDYYYY, GUIDOCIr77Equal}, &Ir77MMDDYYYY::Equal);
        m_patch->AddOperation({GUIDOPIr77MMDDYYYY, GUIDOCIr77Not}, &Ir77MMDDYYYY::Not);
        m_patch->AddOperation({GUIDOPIr77MMDDYYYY, GUIDOCIr77Lesser}, &Ir77MMDDYYYY::Lesser);
        m_patch->AddOperation({GUIDOPIr77MMDDYYYY, GUIDOCIr77Greater}, &Ir77MMDDYYYY::Greater);
        m_patch->AddOperation({GUIDOPIr77MMDDYYYY, GUIDOCIr77Current}, &Ir77MMDDYYYY::Current);

        m_patch->AddOperation({GUIDOPIr77HHMMSS, GUIDOCIr77Assign}, &Ir77HHMMSS::Assign);
        m_patch->AddOperation({GUIDOPIr77HHMMSS, GUIDOCIr77Get}, &Ir77HHMMSS::Get);
        m_patch->AddOperation({GUIDOPIr77HHMMSS, GUIDOCIr77Equal}, &Ir77HHMMSS::Equal);
        m_patch->AddOperation({GUIDOPIr77HHMMSS, GUIDOCIr77Not}, &Ir77HHMMSS::Not);
        m_patch->AddOperation({GUIDOPIr77HHMMSS, GUIDOCIr77Lesser}, &Ir77HHMMSS::Lesser);
        m_patch->AddOperation({GUIDOPIr77HHMMSS, GUIDOCIr77Greater}, &Ir77HHMMSS::Greater);
        m_patch->AddOperation({GUIDOPIr77HHMMSS, GUIDOCIr77Current}, &Ir77HHMMSS::Current);

        m_patch->AddOperation({GUIDOPIr77MaxPath, GUIDOCIr77Assign}, &Ir77MaxPath::Assign);
        m_patch->AddOperation({GUIDOPIr77MaxPath, GUIDOCIr77Get}, &Ir77MaxPath::Get);
        m_patch->AddOperation({GUIDOPIr77MaxPath, GUIDOCIr77Equal}, &Ir77MaxPath::Equal);
        m_patch->AddOperation({GUIDOPIr77MaxPath, GUIDOCIr77Not}, &Ir77MaxPath::Not);

        m_patch->AddOperation({GUIDOPIr77SysID, GUIDOCIr77Assign}, &Ir77SysID::Assign);
        m_patch->AddOperation({GUIDOPIr77SysID, GUIDOCIr77Get}, &Ir77SysID::Get);
        m_patch->AddOperation({GUIDOPIr77SysID, GUIDOCIr77Equal}, &Ir77SysID::Equal);
        m_patch->AddOperation({GUIDOPIr77SysID, GUIDOCIr77Not}, &Ir77SysID::Not);

        m_patch->AddOperation({GUIDOPIr77Hex, GUIDOCIr77Assign}, &Ir77Hex::Assign);
        m_patch->AddOperation({GUIDOPIr77Hex, GUIDOCIr77Get}, &Ir77Hex::Get);
        m_patch->AddOperation({GUIDOPIr77Hex, GUIDOCIr77Equal}, &Ir77Hex::Equal);
        m_patch->AddOperation({GUIDOPIr77Hex, GUIDOCIr77Not}, &Ir77Hex::Not);
        m_patch->AddOperation({GUIDOPIr77Hex, GUIDOCIr77Lesser}, &Ir77Hex::Lesser);
        m_patch->AddOperation({GUIDOPIr77Hex, GUIDOCIr77Greater}, &Ir77Hex::Greater);

        m_patch->AddOperation({GUIDOPIr77TextBlobA, GUIDOCIr77Assign}, &Ir77TextBlobA::Assign);
        m_patch->AddOperation({GUIDOPIr77TextBlobA, GUIDOCIr77Get}, &Ir77TextBlobA::Get);
        m_patch->AddOperation({GUIDOPIr77TextBlobA, GUIDOCIr77Equal}, &Ir77TextBlobA::Equal);
        m_patch->AddOperation({GUIDOPIr77TextBlobA, GUIDOCIr77Not}, &Ir77TextBlobA::Not);

        m_patch->AddOperation({GUIDOPIr77TextBlobW, GUIDOCIr77Assign}, &Ir77TextBlobW::Assign);
        m_patch->AddOperation({GUIDOPIr77TextBlobW, GUIDOCIr77Get}, &Ir77TextBlobW::Get);
        m_patch->AddOperation({GUIDOPIr77TextBlobW, GUIDOCIr77Equal}, &Ir77TextBlobW::Equal);
        m_patch->AddOperation({GUIDOPIr77TextBlobW, GUIDOCIr77Not}, &Ir77TextBlobW::Not);

        // one worker runs every submitted stack, in the order submitted
        m_worker = std::thread([this] { Work(); });
    }

    // stops the worker after the stack it's running; anything still queued ends Failed instead of waiting forever
    ~Ir77TBasic() {
        {
            std::lock_guard<std::mutex> lock{m_queue_mutex};
            m_stopping = true;
        }

        m_queue_ready.notify_all();

        if (m_worker.joinable()) m_worker.join();

        for (auto const& queued : m_queue) {
            std::shared_ptr<IIr77Return const> aborted = Ir77RETURN<Ir77OperationFailed>(nullptr, "Ir77TBasic shut down before the stack ran.");
            std::const_pointer_cast<IIr77Stack>(queued)->Abort(aborted);
        }
    }

   public:
    std::shared_ptr<IIr77Return const> EnlistedAs(std::shared_ptr<IIr77GUID const>& uid) const {
        seat_shared_uuid<&GUIDIIr77Dispatch>(uid);

        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> MemberUuid(std::shared_ptr<IIr77GUID const>& uid) const {
        seat_shared_uuid<&GUIDIr77TBASIC>(uid);

        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> CollectionUuid(std::shared_ptr<IIr77GUID const>& uid) const {
        seat_shared_uuid<&GUIDIr77TBASIC>(uid);

        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    Ir77GUID QueryInterface(Ir77GUID iid, std::shared_ptr<void>& obj) {
        if (iid == GUIDIIr77Enlisted)
            obj = std::shared_ptr<IIr77Enlisted>(shared_from_this(), static_cast<IIr77Enlisted*>(this));

        else if (iid == GUIDIIr77Dispatch)
            obj = std::shared_ptr<IIr77Dispatch>(shared_from_this(), static_cast<IIr77Dispatch*>(this));

        else if (iid == GUIDIr77TBASIC)
            obj = std::shared_ptr<Ir77TBasic>(shared_from_this(), static_cast<Ir77TBasic*>(this));

        else
            return GUIDQueryFailed;

        return GUIDQuerySucceeded;
    }

   public:
    // submit, then wait: the stack runs on the worker in its turn, behind anything submitted before it
    std::shared_ptr<IIr77Return const> Dispatch(std::shared_ptr<IIr77Stack const>& stack) {
        std::shared_ptr<IIr77Return const> submitted = Submit(stack);

        if (submitted->ID() != GUIDIr77OperationSucceeded) return submitted;

        std::shared_ptr<IIr77Return const> waited = stack->Wait();

        if (waited->ID() != GUIDIr77OperationSucceeded) return waited;

        std::shared_ptr<IIr77Return const> condition{};

        std::shared_ptr<IIr77Return const> ended = stack->RunCondition(condition);

        if (ended->ID() != GUIDIr77OperationSucceeded) return ended;

        return condition;
    }

    // Sealed -> Queued (the stack claims its operands), then onto the worker's queue
    std::shared_ptr<IIr77Return const> Submit(std::shared_ptr<IIr77Stack const>& stack) {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        if (!stack) return Ir77RETURN<Ir77InvalidPointer>(this, "Null stack.");

        std::lock_guard<std::mutex> lock{m_queue_mutex};

        if (m_stopping) return Ir77RETURN<Ir77Invalidated>(this, "Ir77TBasic is shutting down.");

        std::shared_ptr<IIr77Return const> queued = std::const_pointer_cast<IIr77Stack>(stack)->Queue();

        if (queued->ID() != GUIDIr77OperationSucceeded) return queued;

        m_queue.push_back(stack);

        m_queue_ready.notify_one();

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    // an empty, open stack for the caller to fill, seal and hand back to Dispatch
    std::shared_ptr<IIr77Return const> NewStack(std::shared_ptr<IIr77Stack>& stack) {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        stack = std::make_shared<Ir77Stack>();

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    // a new operand of the requested type -- the caller owns it
    std::shared_ptr<IIr77Return const> Factory(std::shared_ptr<IIr77GUID const>& uid, std::shared_ptr<IIr77Enlisted>& obj) {
        obj = nullptr;

        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        if (!uid) return Ir77RETURN<Ir77InvalidArgument>(this, "Factory: no operand type.");

        if (*uid == GUIDOPIr77AlphaNumeric)
            obj = std::make_shared<Ir77AlphaNumeric>();

        else if (*uid == GUIDOPIr77Numeric)
            obj = std::make_shared<Ir77Numeric>();

        else if (*uid == GUIDOPIr77UID)
            obj = std::make_shared<Ir77UID>();

        else if (*uid == GUIDOPIr77MMM)
            obj = std::make_shared<Ir77MMM>();

        else if (*uid == GUIDOPIr77CHRONO)
            obj = std::make_shared<Ir77CHRONO>();

        else if (*uid == GUIDOPIr77MMDDYYYY)
            obj = std::make_shared<Ir77MMDDYYYY>();

        else if (*uid == GUIDOPIr77HHMMSS)
            obj = std::make_shared<Ir77HHMMSS>();

        else if (*uid == GUIDOPIr77MaxPath)
            obj = std::make_shared<Ir77MaxPath>();

        else if (*uid == GUIDOPIr77SysID)
            obj = std::make_shared<Ir77SysID>();

        else if (*uid == GUIDOPIr77Hex)
            obj = std::make_shared<Ir77Hex>();

        else if (*uid == GUIDOPIr77TextBlobA)
            obj = std::make_shared<Ir77TextBlobA>();

        else if (*uid == GUIDOPIr77TextBlobW)
            obj = std::make_shared<Ir77TextBlobW>();

        else
            return Ir77RETURN<Ir77InvalidArgument>(this, "Factory: unknown operand type.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    // every pair the patch runs, by name: [{"operand":"GUIDOPIr77Numeric","opcode":"GUIDOCIr77Lesser"}, ...]
    std::shared_ptr<IIr77Return const> Metadata(std::shared_ptr<IIr77Json const>& meta) const {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        std::vector<Ir77Operator> pairs{};

        std::shared_ptr<IIr77Return const> listed = m_patch->Operations(pairs);

        if (listed->ID() != GUIDIr77OperationSucceeded) return listed;

        auto ops = std::make_shared<Ir77Json>(Ir77Json::Array());

        // the dictionaries throw on a GUID they don't hold -- a pair registered without its dictionary entry
        try {
            for (auto const& op : pairs) {
                Ir77Json entry = Ir77Json::Object();

                entry["operand"] = m_operands_dictionary->Name(op.operand);

                entry["opcode"] = m_opcodes_dictionary->Name(op.opcode);

                ops->Push(entry);
            }
        } catch (std::exception const& e) {
            return Ir77RETURN<Ir77KeyNotFound>(this, e.what());
        }

        meta = ops;

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

   private:
    // the worker: take the oldest stack, run it, repeat -- until the server stops
    void Work() {
        for (;;) {
            std::shared_ptr<IIr77Stack const> stack{};

            {
                std::unique_lock<std::mutex> lock{m_queue_mutex};

                m_queue_ready.wait(lock, [this] { return m_stopping || !m_queue.empty(); });

                if (m_stopping) return;

                stack = m_queue.front();

                m_queue.pop_front();
            }

            m_patch->Forward(stack);
        }
    }

   private:
    std::shared_ptr<IIr77Patch> m_patch{nullptr};

    std::shared_ptr<IDOPIr77TBASIC> m_operands_dictionary{nullptr};

    std::shared_ptr<IDOCIr7TBASIC> m_opcodes_dictionary{nullptr};

    // submitted stacks waiting for the worker, oldest first
    std::mutex m_queue_mutex{};

    std::condition_variable m_queue_ready{};

    std::deque<std::shared_ptr<IIr77Stack const>> m_queue{};

    bool m_stopping{false};

    std::thread m_worker{};
};

}  // namespace NSIr77TBasic

#pragma once

#include <chrono>
#include <format>
#include <memory>
#include <atomic>
#include <string>

#include "../dictionary/IDIr77RET.hpp"

#include "../interface/IIr77GUID.hpp"
#include "../interface/IIr77Enlisted.hpp"
#include "../interface/IIr77Return.hpp"

#include "../runtime/Ir77RetLog.hpp"

namespace NSIr77RT {
enum class Ir77RetEnum : unsigned int {
    Ir77RET = 0,
    Ir77Unknown = 1,
    Ir77False = 2,
    Ir77True = 3,
    Ir77IsEqual = 4,
    Ir77IsLesser = 5,
    Ir77IsGreater = 6,
    Ir77InvalidArgument = 7,
    Ir77ValidArgument = 8,
    Ir77OperationFailed = 9,
    Ir77OperationConflict = 10,
    Ir77OperationSucceeded = 11,
    Ir77InvalidOperation = 12,
    Ir77NotConfigured = 13,
    Ir77AlreadyConfigured = 14,
    Ir77ImproperlyConfigured = 15,
    Ir77ProperlyConfigured = 16,
    Ir77MPVMError = 17,
    Ir77OutOfMemory = 18,
    Ir77OutOfRange = 19,
    Ir77KeyNotFound = 20,
    Ir77InvalidPointer = 21,
    Ir77InvalidInterface = 22,
    Ir77InvalidToken = 23,
    Ir77Empty = 24,
    Ir77Dirty = 25,
    Ir77Sealed = 26,
    Ir77Invalidated = 27,
    Ir77NotSystemModule = 28,
    Ir77ModuleNotFound = 29,
    Ir77RTClassNotFound = 30,
    Ir77ProcessNotFound = 31,
    Ir77ProcessNotComplete = 32,
    Ir77ProcessComplete = 33,
    Ir77ImageNotLoaded = 34,
    Ir77MPVMFailed = 35,
    Ir77MPVMSucceeded = 36,
    Ir77DirDoesntExist = 37,
    Ir77DirAlreadyExists = 38,
    Ir77PageAlreadyExists = 39,
    Ir77NoFileOpen = 40,
    Ir77FileDoesntExist = 41,
    Ir77FileAlreadyExists = 42,
    Ir77FileHandleOpen = 43,
    Ir77FileBadFormatting = 44
};
struct Ir77Unknown {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77Unknown; }
};
struct Ir77False {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77False; }
};
struct Ir77True {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77True; }
};
struct Ir77IsEqual {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77IsEqual; }
};
struct Ir77IsLesser {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77IsLesser; }
};
struct Ir77IsGreater {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77IsGreater; }
};
struct Ir77InvalidArgument {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77InvalidArgument; }
};
struct Ir77ValidArgument {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77ValidArgument; }
};
struct Ir77OperationFailed {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77OperationFailed; }
};
struct Ir77OperationConflict {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77OperationConflict; }
};
struct Ir77OperationSucceeded {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77OperationSucceeded; }
};
struct Ir77InvalidOperation {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77InvalidOperation; }
};
struct Ir77NotConfigured {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77NotConfigured; }
};
struct Ir77AlreadyConfigured {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77AlreadyConfigured; }
};
struct Ir77ImproperlyConfigured {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77ImproperlyConfigured; }
};
struct Ir77ProperlyConfigured {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77ProperlyConfigured; }
};
struct Ir77MPVMError {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77MPVMError; }
};
struct Ir77OutOfMemory {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77OutOfMemory; }
};
struct Ir77OutOfRange {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77OutOfRange; }
};
struct Ir77KeyNotFound {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77KeyNotFound; }
};
struct Ir77InvalidPointer {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77InvalidPointer; }
};
struct Ir77InvalidInterface {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77InvalidInterface; }
};
struct Ir77InvalidToken {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77InvalidToken; }
};
struct Ir77Empty {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77Empty; }
};
struct Ir77Dirty {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77Dirty; }
};
struct Ir77Sealed {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77Sealed; }
};
struct Ir77Invalidated {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77Invalidated; }
};
struct Ir77NotSystemModule {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77NotSystemModule; }
};
struct Ir77ModuleNotFound {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77ModuleNotFound; }
};
struct Ir77RTClassNotFound {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77RTClassNotFound; }
};
struct Ir77ProcessNotFound {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77ProcessNotFound; }
};
struct Ir77ProcessNotComplete {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77ProcessNotComplete; }
};
struct Ir77ProcessComplete {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77ProcessComplete; }
};
struct Ir77ImageNotLoaded {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77ImageNotLoaded; }
};
struct Ir77MPVMFailed {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77MPVMFailed; }
};
struct Ir77MPVMSucceeded {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77MPVMSucceeded; }
};
struct Ir77DirDoesntExist {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77DirDoesntExist; }
};
struct Ir77DirAlreadyExists {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77DirAlreadyExists; }
};
struct Ir77PageAlreadyExists {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77PageAlreadyExists; }
};
struct Ir77NoFileOpen {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77NoFileOpen; }
};
struct Ir77FileDoesntExist {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77FileDoesntExist; }
};
struct Ir77FileAlreadyExists {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77FileAlreadyExists; }
};
struct Ir77FileHandleOpen {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77FileHandleOpen; }
};
struct Ir77FileBadFormatting {
    static IIr77GUID const* MemberUUID() { return &GUIDIr77FileBadFormatting; }
};
template <typename T>
class Ir77Return;

template <typename T>
std::shared_ptr<IIr77Return const> Ir77RETURN(IIr77Enlisted const* sender = nullptr, std::string const& message = "") {
    std::shared_ptr<Ir77Return<T>> shared = std::make_shared<Ir77Return<T>>();

    if (sender) {
        std::shared_ptr<void> obj;
        Ir77GUID enlisted_id{(static_cast<unsigned __int128>(0xC052EA89334C43AE) << 64) | 0x9F976D7E354FC406};
        // a sender not owned by a shared_ptr (on the stack, or still in its constructor) can't hand out shared_from_this -- the return goes out without a
        // sender
        try {
            const_cast<IIr77Enlisted*>(sender)->QueryInterface(enlisted_id, obj);
        } catch (std::bad_weak_ptr const&) {
            obj = nullptr;
        }
        if (obj) {
            shared->SetSenderOnce(std::static_pointer_cast<IIr77Enlisted const>(obj));
        }
    }

    if (!message.empty()) Ir77RetLog::Write(std::format("{:%T} ", std::chrono::floor<std::chrono::milliseconds>(std::chrono::system_clock::now())) + message);

    shared->SetMsgOnce(message);

    return shared;
}

template <typename T>
class Ir77Return : public IIr77Return, public std::enable_shared_from_this<Ir77Return<T>> {
   public:
    template <typename U>
    friend std::shared_ptr<IIr77Return const> Ir77RETURN(IIr77Enlisted const*, std::string const&);

   public:
    Ir77Return() {
        m_enlisted_uuid.Generate();

        m_enlisted = std::chrono::steady_clock::now();
    }

    std::shared_ptr<IIr77Return const> EnlistedAs(std::shared_ptr<IIr77GUID const>& uid) const {
        seat_shared_uuid<&GUIDIr77RETURN>(uid);

        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> EnlistedUuid(Ir77GUID& uid) const {
        uid = m_enlisted_uuid;

        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> EnlistedChrono(std::chrono::steady_clock::time_point& t) const {
        t = m_enlisted;

        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> Delist(std::shared_ptr<IIr77Return const>& condition) {
        if (!m_valid.exchange(false)) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        m_invalidation_condition = condition;

        m_delisted = std::chrono::steady_clock::now();

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> DelistedChrono(std::chrono::steady_clock::time_point& t, std::shared_ptr<IIr77Return const>& condition) const {
        t = m_delisted;

        condition = m_invalidation_condition;

        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> SetSender(std::shared_ptr<IIr77Enlisted const>& sender) {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        m_sender = sender;

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> GetSender(std::shared_ptr<IIr77Enlisted const>& sender) const {
        sender = m_sender.lock();

        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> SetSenderMsg(std::string const& msg) {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        m_message = msg;

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> GetSenderMsg(std::string& msg) const {
        msg = m_message;

        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> MemberUuid(std::shared_ptr<IIr77GUID const>& uid) const {
        uid.reset(T::MemberUUID(), [](auto*) {});

        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> CollectionUuid(std::shared_ptr<IIr77GUID const>& uid) const {
        seat_shared_uuid<&GUIDIr77RETURN>(uid);

        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    Ir77GUID QueryInterface(Ir77GUID iid, std::shared_ptr<void>& obj) {
        Ir77GUID enlisted_id{(static_cast<unsigned __int128>(0xC052EA89334C43AE) << 64) | 0x9F976D7E354FC406};
        Ir77GUID return_id{(static_cast<unsigned __int128>(0x4B8F4936CB414575) << 64) | 0x8B58952FE375F7D7};

        if (iid == enlisted_id)
            obj = std::shared_ptr<IIr77Enlisted>(this->shared_from_this(), static_cast<IIr77Enlisted*>(this));

        else if (iid == return_id)
            obj = std::shared_ptr<IIr77Return>(this->shared_from_this(), static_cast<IIr77Return*>(this));

        else if (iid == *static_cast<Ir77GUID const*>(T::MemberUUID()))
            obj = std::shared_ptr<Ir77Return<T>>(this->shared_from_this(), static_cast<Ir77Return<T>*>(this));

        else
            return GUIDQueryFailed;

        return GUIDQuerySucceeded;
    }

    Ir77GUID ID() const { return *static_cast<Ir77GUID const*>(T::MemberUUID()); }

    Ir77GUID GID() const { return GUIDIr77RETURN; }

    std::shared_ptr<IIr77Return const> IsInvalid() const {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Invalidated.");

        return Ir77RETURN<Ir77False>();
    }

    std::shared_ptr<IIr77Return const> IsInvalid(std::shared_ptr<IIr77Return const>& condition) const {
        condition = m_invalidation_condition;

        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Invalidated.");

        return Ir77RETURN<Ir77False>();
    }

   private:
    void SetSenderOnce(std::shared_ptr<IIr77Enlisted const> sender) { m_sender = sender; }

    void SetMsgOnce(std::string const& msg) { m_message = msg; }

    // ── Data ─────────────────────────────────────────────────────
   private:
    Ir77GUID m_enlisted_uuid{};

    std::chrono::steady_clock::time_point m_enlisted{};

    std::chrono::steady_clock::time_point m_delisted{};

    std::weak_ptr<IIr77Enlisted const> m_sender{};

    std::string m_message{""};

    std::atomic<bool> m_valid{true};

    std::shared_ptr<IIr77Return const> m_invalidation_condition{nullptr};
};

}  // namespace NSIr77RT
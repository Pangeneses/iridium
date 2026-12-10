#pragma once

#include <chrono>
#include <memory>

#include "../interface/IIr77GUID.hpp"

#include "../runtime/Ir77GUID.hpp"

namespace NSIr77RT {
struct IIr77Return;

typedef struct IIr77Enlisted {
    IIr77Enlisted() = default;

    virtual std::shared_ptr<IIr77Return const> EnlistedAs(std::shared_ptr<IIr77GUID const>& uid) const = 0;

    virtual std::shared_ptr<IIr77Return const> EnlistedUuid(Ir77GUID& uid) const = 0;

    virtual std::shared_ptr<IIr77Return const> EnlistedChrono(std::chrono::steady_clock::time_point& t) const = 0;

    virtual std::shared_ptr<IIr77Return const> Delist(std::shared_ptr<IIr77Return const>& condition) = 0;

    virtual std::shared_ptr<IIr77Return const> DelistedChrono(std::chrono::steady_clock::time_point& t,
                                                              std::shared_ptr<IIr77Return const>& condition) const = 0;

    virtual std::shared_ptr<IIr77Return const> SetSender(std::shared_ptr<IIr77Enlisted const>& sender) = 0;

    virtual std::shared_ptr<IIr77Return const> GetSender(std::shared_ptr<IIr77Enlisted const>& sender) const = 0;

    virtual std::shared_ptr<IIr77Return const> SetSenderMsg(std::string const& sender) = 0;

    virtual std::shared_ptr<IIr77Return const> GetSenderMsg(std::string& sender) const = 0;

    virtual std::shared_ptr<IIr77Return const> MemberUuid(std::shared_ptr<IIr77GUID const>& uid) const = 0;

    virtual std::shared_ptr<IIr77Return const> CollectionUuid(std::shared_ptr<IIr77GUID const>& uid) const = 0;

    virtual Ir77GUID QueryInterface(Ir77GUID iid, std::shared_ptr<void>& obj) = 0;

    virtual ~IIr77Enlisted() = default;

}* PIr77Enlisted;

inline Ir77GUID const GUIDQuerySucceeded{(static_cast<unsigned __int128>(0x08EE51633DE04390) << 64) | 0xAAAA2CAE6F127E59};
inline Ir77GUID const GUIDQueryFailed{(static_cast<unsigned __int128>(0x33E0AA3E5AFC46E1) << 64) | 0x8207214888E2FA17};

template <typename T>
std::shared_ptr<T> QueryAs(Ir77GUID iid, IIr77Enlisted* obj) {
    std::shared_ptr<void> iface{};

    if (!obj) return nullptr;

    if (obj->QueryInterface(iid, iface) != GUIDQuerySucceeded) return nullptr;

    return std::static_pointer_cast<T>(iface);
}

// const objects: QueryInterface only reads (it hands out shared_from_this), so the cast lives here once instead of at every call site
template <typename T>
std::shared_ptr<T const> QueryAs(Ir77GUID iid, IIr77Enlisted const* obj) {
    return QueryAs<T>(iid, const_cast<IIr77Enlisted*>(obj));
}

template <Ir77GUID const* T>
std::shared_ptr<IIr77GUID const> make_shared_uuid() {
    return std::shared_ptr<IIr77GUID const>(T, [](auto*) {});
}

template <Ir77GUID const* T>
void seat_shared_uuid(std::shared_ptr<IIr77GUID const>& uid) {
    uid.reset(static_cast<IIr77GUID const*>(T), [](auto*) {});
}

}  // namespace NSIr77RT
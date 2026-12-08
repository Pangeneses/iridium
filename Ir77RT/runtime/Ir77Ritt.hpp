#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>

#include "../dictionary/IDIIr77MPVM.hpp"
#include "../dictionary/IDIr77MPVM.hpp"

#include "../interface/IIr77GUID.hpp"
#include "../interface/IIr77Enlisted.hpp"
#include "../interface/IIr77Iterator.hpp"
#include "../interface/IIr77Return.hpp"

#include "../runtime/Ir77GUID.hpp"
#include "../runtime/Ir77Enlisted.hpp"

namespace NSIr77RT {

// backward over a sealed stack's operations
// the position is an index counted from the last operation: 0 is the last operation, size() is end of stack
// (past the first) -- valid from construction, can't dangle; IttAt counts from the last operation too
class Ir77Ritt : public Ir77Enlisted, public IIr77Iterator, public std::enable_shared_from_this<Ir77Ritt> {
   public:
    explicit Ir77Ritt(std::shared_ptr<std::vector<Ir77Operation> const> data) : m_data(std::move(data)) {}

   public:
    std::shared_ptr<IIr77Return const> EnlistedAs(std::shared_ptr<IIr77GUID const>& uid) const {
        seat_shared_uuid<&GUIDIIr77Iterator>(uid);

        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> MemberUuid(std::shared_ptr<IIr77GUID const>& uid) const {
        seat_shared_uuid<&GUIDIr77Ritt>(uid);

        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> CollectionUuid(std::shared_ptr<IIr77GUID const>& uid) const {
        seat_shared_uuid<&GUIDIIr77MPVM>(uid);

        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    Ir77GUID QueryInterface(Ir77GUID iid, std::shared_ptr<void>& obj) {
        if (iid == GUIDIIr77Enlisted)
            obj = std::shared_ptr<IIr77Enlisted>(shared_from_this(), static_cast<IIr77Enlisted*>(this));

        else if (iid == GUIDIIr77Iterator)
            obj = std::shared_ptr<IIr77Iterator>(shared_from_this(), static_cast<IIr77Iterator*>(this));

        else if (iid == GUIDIr77Ritt)
            obj = std::shared_ptr<Ir77Ritt>(shared_from_this(), static_cast<Ir77Ritt*>(this));

        else
            return GUIDQueryFailed;

        return GUIDQuerySucceeded;
    }

   public:
    std::shared_ptr<IIr77Return const> IttBegin() {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        if (Empty()) return Ir77RETURN<Ir77Empty>();

        m_pos = 0;

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    // mov steps from the current position -- the result may land on end of stack, never past it
    std::shared_ptr<IIr77Return const> IttMove(std::int32_t const& mov) {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        if (Empty()) return Ir77RETURN<Ir77Empty>();

        if (!mov) return Ir77RETURN<Ir77InvalidArgument>(this, "Move is zero.");

        std::int64_t at = static_cast<std::int64_t>(m_pos) + mov;

        if (at < 0 || at > static_cast<std::int64_t>(m_data->size())) return Ir77RETURN<Ir77OutOfRange>();

        m_pos = static_cast<std::size_t>(at);

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> IttAt(std::uint32_t const& at) {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        if (Empty()) return Ir77RETURN<Ir77Empty>();

        if (at >= m_data->size()) return Ir77RETURN<Ir77OutOfRange>();

        m_pos = at;

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> IttCurrentOperation(Ir77Operation& current) {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        if (Empty()) return Ir77RETURN<Ir77Empty>();

        if (m_pos >= m_data->size()) return Ir77RETURN<Ir77OutOfRange>();

        current = (*m_data)[m_data->size() - 1 - m_pos];

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> IttEnd() {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        if (Empty()) return Ir77RETURN<Ir77Empty>();

        m_pos = m_data->size();

        return Ir77RETURN<Ir77OperationSucceeded>();
    }

    std::shared_ptr<IIr77Return const> IttEndOfStack() {
        if (!m_valid) return Ir77RETURN<Ir77Invalidated>(this, "Enlisted has been invalidated.");

        if (Empty()) return Ir77RETURN<Ir77Empty>();

        if (m_pos >= m_data->size())
            return Ir77RETURN<Ir77True>();

        else
            return Ir77RETURN<Ir77False>();
    }

   private:
    bool Empty() const { return !m_data || m_data->empty(); }

    // ── Data ─────────────────────────────────────────────────────
   private:
    std::shared_ptr<std::vector<Ir77Operation> const> m_data{};

    std::size_t m_pos{0};
};

}  // namespace NSIr77RT

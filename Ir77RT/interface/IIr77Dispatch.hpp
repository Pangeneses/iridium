#pragma once

#include <memory>

#include "../interface/IIr77GUID.hpp"
#include "../interface/IIr77Enlisted.hpp"
#include "../interface/IIr77Json.hpp"

namespace NSIr77RT {

struct IIr77Stack;
struct IIr77Return;

typedef struct IIr77Dispatch : virtual public IIr77Enlisted {
    IIr77Dispatch() = default;

    // hands a sealed stack over to run and returns at once. The stack is held until its run ends, its operands while
    // it runs. The owner finds out with the stack's Wait or State, and reads the outcome with RunCondition.
    virtual std::shared_ptr<IIr77Return const> Dispatch(std::shared_ptr<IIr77Stack const>& stack) = 0;

    virtual std::shared_ptr<IIr77Return const> NewStack(std::shared_ptr<IIr77Stack>& stack) = 0;

    virtual std::shared_ptr<IIr77Return const> Factory(std::shared_ptr<IIr77GUID const>& uid, std::shared_ptr<IIr77Enlisted>& obj) = 0;

    virtual std::shared_ptr<IIr77Return const> Metadata(std::shared_ptr<IIr77Json const>& meta) const = 0;

    virtual ~IIr77Dispatch() = default;

}* PIr77Dispatch;
}  // namespace NSIr77RT
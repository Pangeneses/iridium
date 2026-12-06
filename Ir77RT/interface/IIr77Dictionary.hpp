#pragma once

#include <string>
#include <map>

#include "../interface/IIr77GUID.hpp"
#include "../interface/IIr77Enlisted.hpp"

namespace NSIr77RT {

typedef struct IIr77Dictionary : virtual public IIr77Enlisted {
    IIr77Dictionary() = default;

    virtual IIr77GUID const* Collection() const = 0;

    virtual IIr77GUID const* Member(std::string const& member) const = 0;

    virtual std::map<std::string, IIr77GUID const*> const& Index() const = 0;

    virtual std::string const& Name(IIr77GUID const& uid) const = 0;

    virtual ~IIr77Dictionary() = default;

}* PIr77Dictionary;

}  // namespace NSIr77RT
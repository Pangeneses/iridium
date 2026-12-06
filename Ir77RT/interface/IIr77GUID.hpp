#pragma once

#include <string>

namespace NSIr77RT {

// read-only face of a GUID: compare, read the value, regenerate, print.
// setting from a string or a raw value is done on Ir77GUID itself (constructors / operator=), never through the interface.
typedef struct IIr77GUID {
    IIr77GUID() = default;

    virtual bool operator==(std::string const& uuid) const = 0;

    virtual bool operator==(IIr77GUID const& uuid) const = 0;

    virtual bool operator==(unsigned __int128 const& uuid) const = 0;

    virtual bool operator!=(std::string const& uuid) const = 0;

    virtual bool operator!=(IIr77GUID const& uuid) const = 0;

    virtual bool operator!=(unsigned __int128 const& uuid) const = 0;

    virtual bool operator<(std::string const& uuid) const = 0;

    virtual bool operator<(IIr77GUID const& uuid) const = 0;

    virtual bool operator<(unsigned __int128 const& uuid) const = 0;

    virtual bool operator>(std::string const& uuid) const = 0;

    virtual bool operator>(IIr77GUID const& uuid) const = 0;

    virtual bool operator>(unsigned __int128 const& uuid) const = 0;

    virtual unsigned __int128 operator()() const = 0;

    virtual void Generate() = 0;

    // this GUID as "{XXXXXXXX-XXXX-XXXX-XXXX-XXXXXXXXXXXX}"
    virtual void ToString(std::string& str) const = 0;

    virtual ~IIr77GUID() = default;

}* PIr77GUID;
}  // namespace NSIr77RT
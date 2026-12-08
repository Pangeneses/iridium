// TBasic as a module: a host loads libIr77TBasic by name and calls Ir77CreateDispatch through dlsym.
// C linkage keeps the symbol name unmangled so it can be found by name; the arguments are C++ types, so host and module
// must be built with the same compiler and standard library. Out-parameters, not a return value, carry them.
// Everything the module hands out (the dispatch, its operands, stacks and returns) is destroyed by module code:
// the host must keep the module loaded until all of it is gone -- simplest is never to unload it.

#include <exception>
#include <memory>

#include "Ir77TBasic.hpp"

extern "C" __attribute__((visibility("default"))) void Ir77CreateDispatch(std::shared_ptr<NSIr77RT::IIr77Return const>* ret, std::shared_ptr<NSIr77RT::IIr77Dispatch>* dispatch) {
    using namespace NSIr77RT;

    if (!ret || !dispatch) return;

    *dispatch = nullptr;

    // nothing may throw across the C boundary
    try {
        auto server = std::make_shared<NSIr77TBasic::Ir77TBasic>();

        *dispatch = QueryAs<IIr77Dispatch>(GUIDIIr77Dispatch, server.get());

        if (!*dispatch) {
            *ret = Ir77RETURN<Ir77InvalidInterface>(nullptr, "Ir77TBasic: no IIr77Dispatch.");
            return;
        }

        *ret = Ir77RETURN<Ir77OperationSucceeded>();
    } catch (std::exception const& e) {
        *dispatch = nullptr;
        *ret = Ir77RETURN<Ir77OperationFailed>(nullptr, e.what());
    } catch (...) {
        *dispatch = nullptr;
        *ret = Ir77RETURN<Ir77OperationFailed>(nullptr, "Ir77TBasic: dispatch creation threw.");
    }
}

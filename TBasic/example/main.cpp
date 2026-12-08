// TBasic example -- a host that loads the TBasic module by name, gets its IIr77Dispatch from the module's C-linkage factory,
// builds operands through Factory, fills a stack from NewStack, dispatches it and reads the results back, each operation's
// own return included. Metadata lists every operand/opcode pair the server runs.
//
// Late bound: nothing here includes the server -- only Ir77RT's interfaces and TBasic's published dictionaries (the GUIDs).
//
//   ./TBasicExample [module]     module defaults to Ir77TBasic, opened as libIr77TBasic.so next to the executable
//
//   Slots:   ID_VALUE  -- the operand's own value (type-checked: Numeric takes Int64, AlphaNumeric takes String, ...)
//            ID_RETURN -- the result of the last operation on it (a Boolean after a compare, the value after a Get)
//   Opcodes: Assign   lhs.VALUE  <- rhs.VALUE
//            Get      lhs.RETURN <- lhs.VALUE
//            Equal / Not / Lesser / Greater   lhs.RETURN <- Boolean(lhs op rhs)
//            Generate / Current               lhs.VALUE  <- new value (rhs unused)

#include <dlfcn.h>

#include <chrono>
#include <cstdint>
#include <format>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "../../Ir77RT/types/Ir77Types.hpp"

#include "../../Ir77RT/interface/IIr77Dispatch.hpp"
#include "../../Ir77RT/interface/IIr77Iterator.hpp"
#include "../../Ir77RT/interface/IIr77Json.hpp"
#include "../../Ir77RT/interface/IIr77Operand.hpp"
#include "../../Ir77RT/interface/IIr77Stack.hpp"

#include "../../Ir77RT/runtime/Ir77Return.hpp"
#include "../../Ir77RT/runtime/Ir77VAR.hpp"

#include "../dictionary/IDMIr77TBASIC.hpp"
#include "../dictionary/IDOCIr77TBASIC.hpp"
#include "../dictionary/IDOPIr77TBASIC.hpp"

using namespace NSIr77RT;
using namespace NSIr77TBasic;

namespace {

// the factory every module exports by this name
using Ir77CreateDispatchFn = void (*)(std::shared_ptr<IIr77Return const>*, std::shared_ptr<IIr77Dispatch>*);

// the host's loader: open the module by name, find its factory, ask it for a dispatch.
// RTLD_NODELETE keeps the module mapped for the life of the process -- everything it hands out is destroyed by its own code.
bool Load(std::string const& module, std::shared_ptr<IIr77Dispatch>& dispatch, std::string& error) {
    std::string file = "lib" + module + ".so";

    void* handle = ::dlopen(file.c_str(), RTLD_NOW | RTLD_LOCAL | RTLD_NODELETE);

    if (!handle) {
        error = std::string{"module not found: "} + ::dlerror();
        return false;
    }

    auto create = reinterpret_cast<Ir77CreateDispatchFn>(::dlsym(handle, "Ir77CreateDispatch"));

    if (!create) {
        error = file + " has no Ir77CreateDispatch";
        return false;
    }

    std::shared_ptr<IIr77Return const> ret{};

    create(&ret, &dispatch);

    if (!ret || ret->ID() != GUIDIr77OperationSucceeded || !dispatch) {
        error = file + ": no dispatch";
        if (ret) {
            std::string msg{};
            ret->GetSenderMsg(msg);
            error += " -- " + msg;
        }
        return false;
    }

    return true;
}

struct Ir77ExampleOperand {
    std::shared_ptr<IIr77GUID const> type{};
    std::shared_ptr<IIr77Operand> operand{};
};

std::string Message(std::shared_ptr<IIr77Return const> const& ret) {
    std::string msg{};
    ret->GetSenderMsg(msg);
    return msg;
}

bool Report(std::string const& label, std::shared_ptr<IIr77Return const> const& ret) {
    bool ok = ret->ID() == GUIDIr77OperationSucceeded;
    std::cout << (ok ? "  [ok]   " : "  [fail] ") << label;
    if (!ok) std::cout << " -- " << Message(ret);
    std::cout << '\n';
    return ok;
}

// the factory hands back an IIr77Enlisted; the stack wants the IIr77Operand face of it
std::shared_ptr<IIr77Return const> Make(std::shared_ptr<IIr77Dispatch> const& dispatch, Ir77GUID* type, Ir77ExampleOperand& out) {
    out.type = std::shared_ptr<IIr77GUID const>(type, [](auto*) {});

    std::shared_ptr<IIr77Enlisted> obj{};
    std::shared_ptr<IIr77Return const> result{};

    if (Failed(dispatch->Factory(out.type, obj), result)) return result;

    out.operand = QueryAs<IIr77Operand>(GUIDIIr77Operand, obj.get());

    if (!out.operand) return Ir77RETURN<Ir77InvalidInterface>(nullptr, "Factory object has no IIr77Operand.");

    return Ir77RETURN<Ir77OperationSucceeded>();
}

template <typename T>
std::shared_ptr<IIr77Return const> Put(Ir77ExampleOperand const& op, typename T::type value) {
    auto var = std::make_shared<Ir77VAR<T>>();
    var->Set(value);

    std::shared_ptr<IIr77Enlisted const> enlisted = var;

    return op.operand->SetIndexed(ID_VALUE, enlisted);
}

template <typename T>
bool Read(Ir77ExampleOperand const& op, std::uint64_t slot, typename T::type& out) {
    std::shared_ptr<IIr77Enlisted const> enlisted{};

    if (op.operand->GetIndexed(slot, enlisted)->ID() != GUIDIr77OperationSucceeded) return false;

    auto var = QueryAs<IIr77VAR<T>>(*static_cast<Ir77GUID const*>(T::M_UUID()), std::const_pointer_cast<IIr77Enlisted>(enlisted).get());

    if (!var) return false;

    out = var->Get();
    return true;
}

Ir77Operation Op(Ir77GUID const& operand, Ir77GUID const& opcode, Ir77ExampleOperand const& lhs, Ir77ExampleOperand const& rhs) {
    return Ir77Operation{Ir77Operator{operand, opcode}, lhs.operand, rhs.operand, nullptr};
}

Ir77Operation Op(Ir77GUID const& operand, Ir77GUID const& opcode, Ir77ExampleOperand const& lhs) {
    return Ir77Operation{Ir77Operator{operand, opcode}, lhs.operand, nullptr, nullptr};
}

// the stack comes from the server, is filled and sealed here, then handed back to run; the caller reads it and releases it
std::shared_ptr<IIr77Return const> Run(std::shared_ptr<IIr77Dispatch> const& dispatch, std::vector<Ir77Operation> const& operations, std::shared_ptr<IIr77Stack>& stack) {
    std::shared_ptr<IIr77Return const> result{};

    if (Failed(dispatch->NewStack(stack), result)) return result;

    for (auto const& operation : operations)
        if (Failed(stack->PushOperation(operation), result)) return result;

    if (Failed(stack->SealStack(), result)) return result;

    std::shared_ptr<IIr77Stack const> sealed = stack;

    return dispatch->Dispatch(sealed);
}

// each operation's own return, kept in the stack by the run -- an operation after a failure never ran and has none
void Returns(std::shared_ptr<IIr77Stack> const& stack) {
    std::shared_ptr<IIr77Iterator const> itt{};

    if (stack->ForwardIterator(itt)->ID() != GUIDIr77OperationSucceeded) return;

    auto fitt = std::const_pointer_cast<IIr77Iterator>(itt);

    std::size_t index{0};

    for (fitt->IttBegin(); fitt->IttEndOfStack()->ID() != GUIDIr77True; fitt->IttMove(1), ++index) {
        Ir77Operation operation{};

        fitt->IttCurrentOperation(operation);

        if (!operation.ret)
            std::cout << "    op " << index << "  not run\n";
        else if (operation.ret->ID() == GUIDIr77OperationSucceeded)
            std::cout << "    op " << index << "  ok\n";
        else
            std::cout << "    op " << index << "  failed -- " << Message(operation.ret) << '\n';
    }
}

std::string Bool(bool b) { return b ? "true" : "false"; }

std::string Uuid(Ir77GUID const& uid) {
    std::string str{};
    uid.ToString(str);
    return str;
}

}  // namespace

int main(int argc, char** argv) {
    Ir77RetLog::Clear();
    Ir77RetLog::Enable();

    std::string module = argc > 1 ? argv[1] : "Ir77TBasic";

    std::shared_ptr<IIr77Dispatch> dispatch{};
    std::string error{};

    if (!Load(module, dispatch, error)) {
        std::cout << error << '\n';
        return 1;
    }

    std::cout << "loaded " << module << "\n\n";

    std::cout << "operands\n";

    Ir77ExampleOperand a{}, b{}, c{}, s1{}, s2{}, u1{}, u2{}, t1{}, h1{}, d1{}, x1{};
    bool ok = true;

    ok &= Report("Numeric a", Make(dispatch, &GUIDOPIr77Numeric, a));
    ok &= Report("Numeric b", Make(dispatch, &GUIDOPIr77Numeric, b));
    ok &= Report("Numeric c", Make(dispatch, &GUIDOPIr77Numeric, c));
    ok &= Report("AlphaNumeric s1", Make(dispatch, &GUIDOPIr77AlphaNumeric, s1));
    ok &= Report("AlphaNumeric s2", Make(dispatch, &GUIDOPIr77AlphaNumeric, s2));
    ok &= Report("UID u1", Make(dispatch, &GUIDOPIr77UID, u1));
    ok &= Report("UID u2", Make(dispatch, &GUIDOPIr77UID, u2));
    ok &= Report("CHRONO t1", Make(dispatch, &GUIDOPIr77CHRONO, t1));
    ok &= Report("HHMMSS h1", Make(dispatch, &GUIDOPIr77HHMMSS, h1));
    ok &= Report("MMDDYYYY d1", Make(dispatch, &GUIDOPIr77MMDDYYYY, d1));
    ok &= Report("Hex x1", Make(dispatch, &GUIDOPIr77Hex, x1));

    ok &= Report("a = 5", Put<Ir77Int64>(a, 5));
    ok &= Report("b = 7", Put<Ir77Int64>(b, 7));
    ok &= Report("s1 = \"Iridium77\"", Put<Ir77String>(s1, "Iridium77"));
    ok &= Report("x1 = \"FF00\"", Put<Ir77String>(x1, "FF00"));

    // the operand checks its value type and format on the way in
    Report("s2 = \"not alpha!\"   (expected to fail)", Put<Ir77String>(s2, "not alpha!"));
    Report("a = \"text\"          (expected to fail)", Put<Ir77String>(a, "text"));

    if (!ok) return 1;

    std::cout << "\nmetadata -- every operand/opcode pair, by name; a client turns the names back into GUIDs with the dictionaries\n";

    std::shared_ptr<IIr77Json const> meta{};

    ok &= Report("metadata", dispatch->Metadata(meta));

    if (meta) {
        IDOPIr77TBASIC operands{};
        IDOCIr7TBASIC opcodes{};
        std::size_t resolved{0};

        for (std::size_t i = 0; i < meta->Size(); ++i) {
            std::string operand_name{}, opcode_name{};

            meta->At(i)->Find("operand")->String(operand_name);
            meta->At(i)->Find("opcode")->String(opcode_name);

            if (i < 3) std::cout << "  " << operand_name << "  " << opcode_name << '\n';

            // the dictionaries hold Ir77GUIDs and throw on a name they don't know
            Ir77Operator op{*static_cast<Ir77GUID const*>(operands.Member(operand_name)), *static_cast<Ir77GUID const*>(opcodes.Member(opcode_name))};

            if (op.operand != Ir77GUID{} && op.opcode != Ir77GUID{}) ++resolved;
        }

        std::cout << "  ... " << meta->Size() << " pairs, " << resolved << " resolved back to GUIDs\n";
    }

    std::cout << "\nstack 1 -- every operation succeeds\n";

    std::shared_ptr<IIr77Stack> stack{};

    ok &= Report("dispatch", Run(dispatch, {
                                               Op(GUIDOPIr77Numeric, GUIDOCIr77Lesser, a, b),         // a.RETURN = 5 < 7
                                               Op(GUIDOPIr77Numeric, GUIDOCIr77Assign, c, a),         // c.VALUE = 5
                                               Op(GUIDOPIr77Numeric, GUIDOCIr77Equal, c, a),          // c.RETURN = 5 == 5
                                               Op(GUIDOPIr77Numeric, GUIDOCIr77Greater, b, a),        // b.RETURN = 7 > 5
                                               Op(GUIDOPIr77AlphaNumeric, GUIDOCIr77Assign, s2, s1),  // s2.VALUE = s1.VALUE
                                               Op(GUIDOPIr77AlphaNumeric, GUIDOCIr77Equal, s2, s1),   // s2.RETURN = true
                                               Op(GUIDOPIr77UID, GUIDOCIr77Generate, u1),             // u1.VALUE = new GUID
                                               Op(GUIDOPIr77UID, GUIDOCIr77Generate, u2),             // u2.VALUE = new GUID
                                               Op(GUIDOPIr77UID, GUIDOCIr77Equal, u1, u2),            // u1.RETURN = false
                                               Op(GUIDOPIr77CHRONO, GUIDOCIr77Current, t1),           // t1.VALUE = now
                                               Op(GUIDOPIr77CHRONO, GUIDOCIr77Get, t1),               // t1.RETURN = t1.VALUE
                                               Op(GUIDOPIr77HHMMSS, GUIDOCIr77Current, h1),           // h1.VALUE = "HH:MM:SS"
                                               Op(GUIDOPIr77MMDDYYYY, GUIDOCIr77Current, d1),         // d1.VALUE = today
                                               Op(GUIDOPIr77Hex, GUIDOCIr77Get, x1),                  // x1.RETURN = "FF00"
                                           }, stack));

    stack->Release();

    bool flag{};
    std::int64_t number{};
    std::string text{};
    Ir77GUID uid{};
    std::chrono::system_clock::time_point when{};

    if (Read<Ir77Boolean>(a, ID_RETURN, flag)) std::cout << "  a < b              " << Bool(flag) << '\n';
    if (Read<Ir77Int64>(c, ID_VALUE, number)) std::cout << "  c                  " << number << '\n';
    if (Read<Ir77Boolean>(c, ID_RETURN, flag)) std::cout << "  c == a             " << Bool(flag) << '\n';
    if (Read<Ir77Boolean>(b, ID_RETURN, flag)) std::cout << "  b > a              " << Bool(flag) << '\n';
    if (Read<Ir77String>(s2, ID_VALUE, text)) std::cout << "  s2                 " << text << '\n';
    if (Read<Ir77Boolean>(s2, ID_RETURN, flag)) std::cout << "  s2 == s1           " << Bool(flag) << '\n';
    if (Read<Ir77UUID>(u1, ID_VALUE, uid)) std::cout << "  u1                 " << Uuid(uid) << '\n';
    if (Read<Ir77UUID>(u2, ID_VALUE, uid)) std::cout << "  u2                 " << Uuid(uid) << '\n';
    if (Read<Ir77Boolean>(u1, ID_RETURN, flag)) std::cout << "  u1 == u2           " << Bool(flag) << '\n';
    if (Read<Ir77TimePoint>(t1, ID_RETURN, when))
        std::cout << "  t1 (get)           " << std::format("{:%F %T}", std::chrono::floor<std::chrono::seconds>(when)) << " UTC\n";
    if (Read<Ir77String>(h1, ID_VALUE, text)) std::cout << "  h1                 " << text << '\n';
    if (Read<Ir77String>(d1, ID_VALUE, text)) std::cout << "  d1                 " << text << '\n';
    if (Read<Ir77String>(x1, ID_RETURN, text)) std::cout << "  x1 (get)           " << text << '\n';

    std::cout << "\nstack 2 -- second operation fails, the stack stops there and ends Failed\n";

    Report("dispatch   (expected to fail)", Run(dispatch, {
                                                              Op(GUIDOPIr77Numeric, GUIDOCIr77Assign, c, b),   // c.VALUE = 7
                                                              Op(GUIDOPIr77Numeric, GUIDOCIr77Assign, c, s1),  // s1 holds a String, not an Int64
                                                              Op(GUIDOPIr77Numeric, GUIDOCIr77Assign, c, a),   // never runs
                                                          }, stack));

    Returns(stack);

    stack->Release();

    if (Read<Ir77Int64>(c, ID_VALUE, number)) std::cout << "  c                  " << number << "   (first operation ran, third did not)\n";

    std::cout << "\nstack 3 -- an opcode with no patched implementation\n";

    Report("dispatch   (expected to fail)", Run(dispatch, {
                                                              Op(GUIDOPIr77Numeric, GUIDOCIr77Generate, a),
                                                          }, stack));

    stack->Release();

    std::cout << "\nlog: /tmp/Ir77RetLog.txt\n";

    return ok ? 0 : 1;
}

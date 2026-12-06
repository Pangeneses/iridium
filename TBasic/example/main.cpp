// TBasic example -- builds operands through the Ir77Basic factory, fills a stack of operations, dispatches it and reads the results back.
//
//   Slots:   ID_VALUE  -- the operand's own value (type-checked: Numeric takes Int64, AlphaNumeric takes String, ...)
//            ID_RETURN -- the result of the last operation on it (a Boolean after a compare, the value after a Get)
//   Opcodes: Assign   lhs.VALUE  <- rhs.VALUE
//            Get      lhs.RETURN <- lhs.VALUE
//            Equal / Not / Lesser / Greater   lhs.RETURN <- Boolean(lhs op rhs)
//            Generate / Current               lhs.VALUE  <- new value (rhs unused)

#include <chrono>
#include <cstdint>
#include <format>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "../../Ir77RT/types/Ir77Types.hpp"
#include "../../Ir77RT/runtime/Ir77Stack.hpp"

#include "../server/Ir77TBasic.hpp"

using namespace NSIr77RT;
using namespace NSIr77TBasic;

namespace {

struct Ir77ExampleOperand {
    std::shared_ptr<IIr77GUID const> type{};
    std::uint64_t id{CREATE_NEW};
    std::shared_ptr<IIr77Operand const> operand{};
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
    out.id = CREATE_NEW;

    std::shared_ptr<IIr77Enlisted> obj{};
    std::shared_ptr<IIr77Return const> result{};

    if (Failed(dispatch->Factory(out.type, obj, out.id), result)) return result;

    out.operand = QueryAs<IIr77Operand>(GUIDIIr77Operand, obj.get());

    if (!out.operand) return Ir77RETURN<Ir77InvalidInterface>(nullptr, "Factory object has no IIr77Operand.");

    return Ir77RETURN<Ir77OperationSucceeded>();
}

template <typename T>
std::shared_ptr<IIr77Return const> Put(Ir77ExampleOperand const& op, typename T::type value) {
    auto var = std::make_shared<Ir77VAR<T>>();
    var->Set(value);

    std::shared_ptr<IIr77Enlisted const> enlisted = var;

    return std::const_pointer_cast<IIr77Operand>(op.operand)->SetIndexed(ID_VALUE, enlisted);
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

std::shared_ptr<IIr77Return const> Run(std::shared_ptr<IIr77Dispatch> const& dispatch, std::vector<Ir77Operation> const& operations) {
    auto stack = std::make_shared<Ir77Stack>();
    std::shared_ptr<IIr77Return const> result{};

    for (auto const& operation : operations)
        if (Failed(stack->PushOperation(operation), result)) return result;

    if (Failed(stack->SealStack(), result)) return result;

    std::shared_ptr<IIr77Stack const> sealed = stack;

    return dispatch->Dispatch(sealed);
}

std::string Bool(bool b) { return b ? "true" : "false"; }

std::string Uuid(std::shared_ptr<IIr77GUID> const& uid) {
    std::string str{};
    if (uid) uid->ToString((*uid)(), str);
    return str;
}

}  // namespace

int main() {
    Ir77RetLog::Clear();
    Ir77RetLog::Enable();

    auto basic = std::make_shared<Ir77Basic>();

    std::shared_ptr<IIr77Dispatch> dispatch = QueryAs<IIr77Dispatch>(GUIDIIr77Dispatch, basic.get());

    if (!dispatch) {
        std::cout << "Ir77Basic has no IIr77Dispatch\n";
        return 1;
    }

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

    std::cout << "\nstack 1 -- every operation succeeds\n";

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
                                           }));

    bool flag{};
    std::int64_t number{};
    std::string text{};
    std::shared_ptr<IIr77GUID> uid{};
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

    std::cout << "\nstack 2 -- second operation fails, the stack stops there and is invalidated\n";

    Report("dispatch   (expected to fail)", Run(dispatch, {
                                                              Op(GUIDOPIr77Numeric, GUIDOCIr77Assign, c, b),   // c.VALUE = 7
                                                              Op(GUIDOPIr77Numeric, GUIDOCIr77Assign, c, s1),  // s1 holds a String, not an Int64
                                                              Op(GUIDOPIr77Numeric, GUIDOCIr77Assign, c, a),   // never runs
                                                          }));

    if (Read<Ir77Int64>(c, ID_VALUE, number)) std::cout << "  c                  " << number << "   (first operation ran, third did not)\n";

    std::cout << "\nstack 3 -- an opcode with no patched implementation\n";

    Report("dispatch   (expected to fail)", Run(dispatch, {
                                                              Op(GUIDOPIr77Numeric, GUIDOCIr77Generate, a),
                                                          }));

    std::cout << "\ngarbage\n";

    for (auto* op : {&a, &b, &c, &s1, &s2, &u1, &u2, &t1, &h1, &d1, &x1}) {
        if (!Report("collect", dispatch->Garbage(op->type, op->id))) ok = false;
        op->operand = nullptr;
    }

    std::cout << "\nlog: /tmp/Ir77RetLog.txt\n";

    return ok ? 0 : 1;
}

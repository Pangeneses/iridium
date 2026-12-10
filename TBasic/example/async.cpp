// async dispatch tests -- a host loading the TBasic module like main.cpp: submit order, operands and stacks blocked while
// running, Dispatch as submit + wait, empty stacks, client threads racing on one operand, shutdown with work queued.
// Not built by CMake; kept for reading and for running by hand. ASYNC_N sets the long stacks' size (default 300000).
#include <dlfcn.h>
#include <atomic>
#include <cstdio>
#include <string>
#include <thread>
#include <vector>
#include <cstdlib>

#include "../dictionary/IDMIr77TBASIC.hpp"
#include "../dictionary/IDOCIr77TBASIC.hpp"
#include "../dictionary/IDOPIr77TBASIC.hpp"

#include "../../Ir77RT/interface/IIr77Dispatch.hpp"
#include "../../Ir77RT/interface/IIr77Iterator.hpp"
#include "../../Ir77RT/interface/IIr77Operand.hpp"
#include "../../Ir77RT/interface/IIr77Stack.hpp"
#include "../../Ir77RT/runtime/Ir77Return.hpp"
#include "../../Ir77RT/runtime/Ir77VAR.hpp"

#include "../../Ir77RT/types/Ir77Types.hpp"

using namespace NSIr77RT;
using namespace NSIr77TBasic;

using Fn = void (*)(std::shared_ptr<IIr77Return const>*, std::shared_ptr<IIr77Dispatch>*);

static int fails = 0;

static void C(bool c, const char* m) {
    std::printf("  [%s] %s\n", c ? "ok" : "FAIL", m);
    if (!c) ++fails;
}

static std::shared_ptr<IIr77Dispatch> Load() {
    void* h = dlopen("libIr77TBasic.so", RTLD_NOW | RTLD_LOCAL | RTLD_NODELETE);
    auto f = reinterpret_cast<Fn>(dlsym(h, "Ir77CreateDispatch"));
    std::shared_ptr<IIr77Return const> r;
    std::shared_ptr<IIr77Dispatch> d;
    f(&r, &d);
    return d;
}

static std::shared_ptr<IIr77Operand> Num(std::shared_ptr<IIr77Dispatch> const& d, std::int64_t v) {
    std::shared_ptr<IIr77GUID const> t(&GUIDOPIr77Numeric, [](auto*) {});
    std::shared_ptr<IIr77Enlisted> o;
    d->Factory(t, o);
    auto op = QueryAs<IIr77Operand>(GUIDIIr77Operand, o.get());
    auto var = std::make_shared<Ir77VAR<Ir77Int64>>();
    var->Set(v);
    std::shared_ptr<IIr77Enlisted const> e = var;
    op->SetIndexed(ID_VALUE, e);
    return op;
}

static bool Val(std::shared_ptr<IIr77Operand> const& op, std::uint64_t slot, std::int64_t& out) {
    std::shared_ptr<IIr77Enlisted const> e;
    if (op->GetIndexed(slot, e)->ID() != GUIDIr77OperationSucceeded) return false;
    auto v = QueryAs<IIr77VAR<Ir77Int64>>(GUIDOPIr77Int64, std::const_pointer_cast<IIr77Enlisted>(e).get());
    if (!v) return false;
    out = v->Get();
    return true;
}

static bool Flag(std::shared_ptr<IIr77Operand> const& op, bool& out) {
    std::shared_ptr<IIr77Enlisted const> e;
    if (op->GetIndexed(ID_RETURN, e)->ID() != GUIDIr77OperationSucceeded) return false;
    auto v = QueryAs<IIr77VAR<Ir77Boolean>>(GUIDOPIr77Boolean, std::const_pointer_cast<IIr77Enlisted>(e).get());
    if (!v) return false;
    out = v->Get();
    return true;
}

static Ir77Operation Op(Ir77GUID const& oc, std::shared_ptr<IIr77Operand> const& l, std::shared_ptr<IIr77Operand> const& r) {
    return Ir77Operation{Ir77Operator{GUIDOPIr77Numeric, oc}, l, r, nullptr};
}

static std::shared_ptr<IIr77Stack> Sealed(std::shared_ptr<IIr77Dispatch> const& d, std::vector<Ir77Operation> const& ops) {
    std::shared_ptr<IIr77Stack> s;
    d->NewStack(s);
    for (auto const& o : ops) s->PushOperation(o);
    s->SealStack();
    return s;
}

static std::size_t N() {
    char const* e = std::getenv("ASYNC_N");
    return e ? std::strtoul(e, nullptr, 10) : 300000;
}

static Ir77StackState St(std::shared_ptr<IIr77Stack> const& s) {
    Ir77StackState x{};
    s->State(x);
    return x;
}
static bool Busy(std::shared_ptr<IIr77Stack> const& s) {
    auto x = St(s);
    return x == Ir77StackState::Queued || x == Ir77StackState::Running;
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);

    auto d = Load();
    if (!d) {
        std::puts("load failed");
        return 1;
    }

    std::puts("order: queued stacks share operands and run in submit order");
    {
        auto a = Num(d, 5), b = Num(d, 7), c = Num(d, 0);
        auto s1 = Sealed(d, {Op(GUIDOCIr77Assign, c, a)});
        auto s2 = Sealed(d, {Op(GUIDOCIr77Equal, c, a)});
        auto s3 = Sealed(d, {Op(GUIDOCIr77Assign, c, b)});
        std::shared_ptr<IIr77Stack const> k1 = s1, k2 = s2, k3 = s3;
        C(d->Dispatch(k1)->ID() == GUIDIr77OperationSucceeded, "submit 1");
        {
            auto r = d->Dispatch(k2);
            std::string m;
            r->GetSenderMsg(m);
            std::printf("    submit2: %s\n", m.c_str());
            C(r->ID() == GUIDIr77OperationSucceeded, "submit 2 sharing c");
        }
        C(d->Dispatch(k3)->ID() == GUIDIr77OperationSucceeded, "submit 3 sharing c");
        s3->Wait();
        s2->Wait();
        s1->Wait();
        bool eq{};
        std::int64_t v{};
        C(Flag(c, eq) && eq, "stack 2 saw stack 1's assign (ran after it)");
        C(Val(c, ID_VALUE, v) && v == 7, "stack 3 ran last: c = 7");
        C(St(s1) == Ir77StackState::Complete && St(s2) == Ir77StackState::Complete && St(s3) == Ir77StackState::Complete, "all three Complete");
        s1->Release();
        s2->Release();
        s3->Release();
    }

    std::puts("blocked while running: operands and the stack");
    {
        auto a = Num(d, 5), b = Num(d, 7);
        std::vector<Ir77Operation> many(N(), Op(GUIDOCIr77Lesser, a, b));
        auto s = Sealed(d, many);
        std::shared_ptr<IIr77Stack const> k = s;
        C(d->Dispatch(k)->ID() == GUIDIr77OperationSucceeded, "submit long stack");
        C(d->Dispatch(k)->ID() != GUIDIr77OperationSucceeded, "same stack can't be submitted twice");
        int checked = 0, leaked = 0, refused_stack = 0, stack_checks = 0;
        while (Busy(s)) {
            bool before = St(s) == Ir77StackState::Running;
            std::shared_ptr<IIr77Enlisted const> e;
            auto r = a->GetIndexed(ID_VALUE, e);
            bool after = St(s) == Ir77StackState::Running;
            if (before && after) {
                ++checked;
                if (r->ID() != GUIDIr77OperationConflict) ++leaked;
            }
            if (before) {
                std::shared_ptr<IIr77Iterator> it;
                bool iter_refused = s->ForwardIterator(it)->ID() != GUIDIr77OperationSucceeded;
                if (St(s) == Ir77StackState::Running) {
                    ++stack_checks;
                    if (iter_refused) ++refused_stack;
                }
            }
        }
        std::printf("    (%d operand checks, %d stack checks while running)\n", checked, stack_checks);
        C(checked > 0, "operand was checked while the stack ran");
        C(leaked == 0, "every operand call while running got Ir77OperationConflict");
        C(stack_checks > 0 && refused_stack == stack_checks, "iterating refused while running");
        C(s->Wait()->ID() == GUIDIr77OperationSucceeded && St(s) == Ir77StackState::Complete, "Wait returns, Complete");
        std::int64_t v{};
        C(Val(a, ID_VALUE, v) && v == 5, "operand usable again once Wait returns");
        C(s->Release()->ID() == GUIDIr77OperationSucceeded, "released after the run");
    }

    std::puts("a queued stack can't be read, released or delisted");
    {
        auto a = Num(d, 5), b = Num(d, 7), x = Num(d, 1);
        std::vector<Ir77Operation> many(N(), Op(GUIDOCIr77Lesser, a, b));
        auto big = Sealed(d, many);
        auto queued = Sealed(d, {Op(GUIDOCIr77Equal, x, x)});
        std::shared_ptr<IIr77Stack const> kb = big, kq = queued;
        d->Dispatch(kb);
        d->Dispatch(kq);
        int checks = 0, refused = 0;
        while (St(queued) == Ir77StackState::Queued) {
            std::shared_ptr<IIr77Iterator> it;
            auto why = Ir77RETURN<Ir77ProcessComplete>(nullptr, "test");
            bool r1 = queued->ForwardIterator(it)->ID() != GUIDIr77OperationSucceeded;
            bool r2 = queued->Release()->ID() != GUIDIr77OperationSucceeded;
            bool r3 = queued->Delist(why)->ID() != GUIDIr77OperationSucceeded;
            if (St(queued) == Ir77StackState::Queued) {
                ++checks;
                if (r1 && r2 && r3) ++refused;
            }
            if (checks >= 1000) break;
        }
        C(checks > 0 && refused == checks, "iterate, release and delist all refused while queued");
        std::int64_t v{};
        C(Val(x, ID_VALUE, v) && v == 1, "a queued stack's operands are still usable before its run");
        big->Wait();
        queued->Wait();
        C(St(big) == Ir77StackState::Complete && St(queued) == Ir77StackState::Complete, "both ran to Complete");
        big->Release();
        queued->Release();
    }

    std::puts("dispatch returns at once; wait for the result");
    {
        auto a = Num(d, 1), b = Num(d, 2);
        auto s = Sealed(d, {Op(GUIDOCIr77Lesser, a, b)});
        std::shared_ptr<IIr77Stack const> k = s;
        C(d->Dispatch(k)->ID() == GUIDIr77OperationSucceeded && s->Wait()->ID() == GUIDIr77OperationSucceeded, "dispatch, then wait");
        bool lt{};
        C(Flag(a, lt) && lt, "result there when Wait returns");
        auto bad = Sealed(d, {Op(GUIDOCIr77Generate, a, nullptr)});
        std::shared_ptr<IIr77Stack const> kb = bad;
        d->Dispatch(kb);
        bad->Wait();
        std::shared_ptr<IIr77Return const> why;
        bad->RunCondition(why);
        C(why && why->ID() == GUIDIr77InvalidOperation, "a failed run's condition through RunCondition");
        s->Release();
        bad->Release();
    }

    std::puts("wait and empty stacks");
    {
        auto s = Sealed(d, {});
        C(s->Wait()->ID() == GUIDIr77InvalidOperation, "Wait on a stack never submitted returns at once");
        std::shared_ptr<IIr77Stack const> k = s;
        C(d->Dispatch(k)->ID() == GUIDIr77OperationSucceeded && s->Wait()->ID() == GUIDIr77OperationSucceeded && St(s) == Ir77StackState::Complete,
          "empty stack runs to Complete");
        s->Release();
    }

    std::puts("client threads racing on one operand");
    {
        auto a = Num(d, 3);
        std::atomic<int> ok{0}, conflict{0}, other{0};
        std::vector<std::thread> threads;
        for (int t = 0; t < 4; ++t)
            threads.emplace_back([&, t] {
                for (int i = 0; i < 20000; ++i) {
                    auto var = std::make_shared<Ir77VAR<Ir77Int64>>();
                    var->Set(t);
                    std::shared_ptr<IIr77Enlisted const> e = var;
                    auto r = a->SetIndexed(ID_VALUE, e);
                    if (r->ID() == GUIDIr77OperationSucceeded)
                        ++ok;
                    else if (r->ID() == GUIDIr77OperationConflict)
                        ++conflict;
                    else
                        ++other;
                }
            });
        for (auto& th : threads) th.join();
        std::printf("    (%d written, %d refused as busy)\n", ok.load(), conflict.load());
        C(other == 0 && ok + conflict == 80000, "every call either wrote or was refused as busy");
    }

    std::puts("shutdown with work queued");
    {
        auto d2 = Load();
        auto a = Num(d2, 5), b = Num(d2, 7);
        std::vector<Ir77Operation> many(N(), Op(GUIDOCIr77Lesser, a, b));
        auto big = Sealed(d2, many);
        auto small = Sealed(d2, {Op(GUIDOCIr77Equal, a, b)});
        std::shared_ptr<IIr77Stack const> kb = big, ks = small;
        d2->Dispatch(kb);
        d2->Dispatch(ks);
        while (St(big) == Ir77StackState::Queued) std::this_thread::yield();
        d2.reset();  // last reference: the server stops after the stack it's running
        C(St(big) == Ir77StackState::Complete, "the running stack finished");
        C(small->Wait()->ID() == GUIDIr77OperationSucceeded && St(small) == Ir77StackState::Failed, "the queued stack ended Failed, Wait didn't hang");
        std::shared_ptr<IIr77Return const> why;
        small->RunCondition(why);
        std::string m;
        if (why)
            why->GetSenderMsg(m);
        else
            m = "(no condition)";
        C(m.find("shut down") != std::string::npos, "its condition says the server shut down");
        big->Release();
        small->Release();
    }

    std::printf("%s\n", fails ? "FAILURES" : "all passed");
    return fails;
}

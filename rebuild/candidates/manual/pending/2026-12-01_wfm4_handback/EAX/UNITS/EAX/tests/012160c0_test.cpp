// Behaviour test for 0x012160C0, the EH unwind funclet of 0x00C4E2F0 CCodaEAX::CreateEAXListener (R-WFM4-1). The test links the row
// object itself (the /O2 /EHsc compile of the parent row, which holds the funclet), so the code run is retail's form, funclet included.
// The engine headers declare CreateEAXListener and m_pEAXListener private; an explicit instantiation (which skips access checks)
// takes their member pointers, so the row's own mangled symbol ?CreateEAXListener@CCodaEAX@@AAEHXZ is what the test calls.
// CodaMalloc / CodaFree and the CEAXListener constructor are instrumented stubs. Checks: a constructor that throws makes the funclet
// hand the block to the class operator delete (CodaFree once, on the CodaMalloc block), the exception reaches the caller and
// m_pEAXListener is left as it was; then the normal path: one CodaMalloc of 0x4f0, the constructor on that block with EAX1, the
// block stored, 0 returned, nothing freed.
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CCODAEAX_SOURCE_BINDERS
#define FABLE_RETAIL_CEAXLISTENER_CREATE_PASS30
#include "engine/CCodaEAX.h"
#include "engine/CEAXListener.h"

typedef int (CCodaEAX::*CreateFn)();
typedef CEAXListener* CCodaEAX::*ListenerField;
static CreateFn g_create;
static ListenerField g_listener;
template<CreateFn F, ListenerField M> struct MemberAccess {
    MemberAccess() { g_create = F; g_listener = M; }
    static MemberAccess instance;
};
template<CreateFn F, ListenerField M> MemberAccess<F, M> MemberAccess<F, M>::instance;
template struct MemberAccess<&CCodaEAX::CreateEAXListener, &CCodaEAX::m_pEAXListener>;

static double g_block[(0x4f0 + sizeof(double) - 1) / sizeof(double)];
static int g_mallocCalls, g_freeCalls, g_ctorCalls;
static unsigned int g_mallocSize;
static void* g_freed;
static void* g_ctorThis;
static int g_ctorVersion;
static bool g_throw;
extern "C" void* __cdecl CodaMalloc(unsigned int size) { ++g_mallocCalls; g_mallocSize = size; return g_block; }
extern "C" void __cdecl CodaFree(void* p) { ++g_freeCalls; g_freed = p; }
CEAXListener::CEAXListener(EAXVERSION eaxVersion)
{
    ++g_ctorCalls; g_ctorThis = this; g_ctorVersion = eaxVersion;
    if (g_throw) throw 7;
}
CEAXListener::~CEAXListener() {}

static void reset() { g_mallocCalls = g_freeCalls = g_ctorCalls = 0; g_mallocSize = 0; g_freed = g_ctorThis = 0; g_ctorVersion = -1; }

int main()
{
    static double storage[(sizeof(CCodaEAX) + sizeof(double) - 1) / sizeof(double)];
    memset(storage, 0x5a, sizeof(storage));
    CCodaEAX* eax = reinterpret_cast<CCodaEAX*>(storage);
    if (!g_create || !g_listener) { puts("012160c0_TEST FAIL access"); return 1; }
    CEAXListener* const before = eax->*g_listener;

    reset(); g_throw = true;
    int caught = 0;
    try { (eax->*g_create)(); } catch (int e) { caught = e; }
    if (caught != 7 || g_mallocCalls != 1 || g_mallocSize != 0x4f0 || g_ctorCalls != 1 || g_ctorThis != (void*)g_block ||
        g_freeCalls != 1 || g_freed != (void*)g_block || eax->*g_listener != before) {
        puts("012160c0_TEST FAIL unwind"); return 2;
    }

    reset(); g_throw = false;
    int r = (eax->*g_create)();
    if (r != 0 || g_mallocCalls != 1 || g_ctorCalls != 1 || g_ctorVersion != EAX1 || g_freeCalls != 0 ||
        eax->*g_listener != (CEAXListener*)(void*)g_block) {
        puts("012160c0_TEST FAIL create"); return 3;
    }
    puts("012160c0_TEST PASS");
    return 0;
}

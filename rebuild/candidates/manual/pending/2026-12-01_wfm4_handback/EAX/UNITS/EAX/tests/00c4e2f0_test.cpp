// Behaviour test for 0x00C4E2F0 CCodaEAX::CreateEAXListener (R-WFM4-1): the row text below is pasted verbatim and compiled against
// the engine headers it uses (CCodaEAX.h, CEAXListener.h, CCodaObjectBase.h); CodaMalloc / CodaFree and the CEAXListener constructor
// are instrumented stubs. Checks: one CodaMalloc of sizeof(CEAXListener) = 0x4f0, the constructor runs once on that block with EAX1,
// the block is stored in m_pEAXListener and 0 is returned; a failed allocation stores null without running the constructor.
#include <stdio.h>
#include <string.h>
#define private public
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
// ---- row text (rebuild/src/compiled/00/c4/unattributed_CreateProgress00c4e2f0_00c4e2f0.cpp), verbatim ----
// 00c4e2f0 CCodaEAX::CreateEAXListener
// Leaf: ?CreateEAXListener@CCodaEAX@@AAEHXZ
#define FABLE_RETAIL_CCODAEAX_SOURCE_BINDERS
#define FABLE_RETAIL_CEAXLISTENER_CREATE_PASS30
#include "engine/CCodaEAX.h"
#include "engine/CEAXListener.h"

int CCodaEAX::CreateEAXListener()
{
    m_pEAXListener = new CEAXListener(EAX1);
    return 0;
}
// ---- end of row text ----
#undef private

static double g_block[(0x4f0 + sizeof(double) - 1) / sizeof(double)];
static int g_mallocCalls, g_freeCalls, g_ctorCalls;
static unsigned int g_mallocSize;
static void* g_freed;
static void* g_ctorThis;
static int g_ctorVersion;
static bool g_failAlloc;
extern "C" void* __cdecl CodaMalloc(unsigned int size)
{
    ++g_mallocCalls; g_mallocSize = size;
    return g_failAlloc ? 0 : (void*)g_block;
}
extern "C" void __cdecl CodaFree(void* p) { ++g_freeCalls; g_freed = p; }
CEAXListener::CEAXListener(EAXVERSION eaxVersion) { ++g_ctorCalls; g_ctorThis = this; g_ctorVersion = eaxVersion; }
CEAXListener::~CEAXListener() {}

static void reset() { g_mallocCalls = g_freeCalls = g_ctorCalls = 0; g_mallocSize = 0; g_freed = g_ctorThis = 0; g_ctorVersion = -1; }

int main()
{
    static double storage[(sizeof(CCodaEAX) + sizeof(double) - 1) / sizeof(double)];
    memset(storage, 0x5a, sizeof(storage));
    CCodaEAX* eax = reinterpret_cast<CCodaEAX*>(storage);
    if (sizeof(CEAXListener) != 0x4f0 || (char*)&eax->m_pEAXListener - (char*)eax != 0xe4) { puts("00c4e2f0_TEST FAIL layout"); return 1; }
    CCodaEAX::EAX_MODE mode = eax->m_iMode;

    reset(); g_failAlloc = false;
    int r = eax->CreateEAXListener();
    if (r != 0 || g_mallocCalls != 1 || g_mallocSize != 0x4f0 || g_ctorCalls != 1 || g_ctorThis != (void*)g_block ||
        g_ctorVersion != EAX1 || eax->m_pEAXListener != (CEAXListener*)(void*)g_block || g_freeCalls != 0 || eax->m_iMode != mode) {
        puts("00c4e2f0_TEST FAIL create"); return 2;
    }

    reset(); g_failAlloc = true;
    r = eax->CreateEAXListener();
    if (r != 0 || g_mallocCalls != 1 || g_ctorCalls != 0 || eax->m_pEAXListener != 0 || g_freeCalls != 0) {
        puts("00c4e2f0_TEST FAIL null allocation"); return 3;
    }
    puts("00c4e2f0_TEST PASS");
    return 0;
}

// Behaviour test of 0x00CAF680: links with the row's object, the callees are supplied here.
#include <stdio.h>
#include <string.h>
struct CRITICAL_SECTION { void* DebugInfo; long LockCount, RecursionCount; void* OwningThread; void* LockSemaphore; unsigned long SpinCount; };
struct IUnknown; struct _GUID; struct tagVARIANT; class CCmdQueue;
class CDeferredCommand {                        // 0x50 bytes; its constructor 0x00CAF230 is supplied here
    unsigned char m_raw[0x50];
public:
    CDeferredCommand(CCmdQueue* pQ, IUnknown* pUnk, long* phr, IUnknown* pUnkExecutor, double time, _GUID* iid, long dispidMethod, short wFlags, long cArgs,
                     tagVARIANT* pDispParams, tagVARIANT* pvarResult, short* puArgErr, int bStream);
};
class __declspec(novtable) CCmdQueue {
public:
    virtual long New(CDeferredCommand** ppCmd, IUnknown* pUnk, double time, _GUID* iid, long dispidMethod, short wFlags, long cArgs,
                     tagVARIANT* pDispParams, tagVARIANT* pvarResult, short* puArgErr, int bStream);
};
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail = 1; printf("check failed: line %d\n", __LINE__); } } while (0)
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION* section);
static bool Free(void* section) { return ((long*)section)[2] == 0 && ((long*)section)[3] == 0; }   // RecursionCount, OwningThread
static __int64 g_mem[14];                       // the queue's storage: m_Lock +0x08
static CRITICAL_SECTION& Lock() { return *(CRITICAL_SECTION*)&g_mem[1]; }
static int g_ctor = 0, g_null = 0, g_args = 0; static long g_result = 0;
void* operator new(unsigned int size) { static __int64 cmd[10]; CHECK(size == 0x50); return g_null ? 0 : cmd; }
void operator delete(void*) {}
CDeferredCommand::CDeferredCommand(CCmdQueue* pQ, IUnknown* pUnk, long* phr, IUnknown* pUnkExecutor, double time, _GUID* iid, long dispidMethod, short wFlags,
    long cArgs, tagVARIANT* pDispParams, tagVARIANT* pvarResult, short* puArgErr, int bStream)
{
    ++g_ctor;
    g_args = pQ == (CCmdQueue*)g_mem && pUnk == 0 && *phr == 0 && pUnkExecutor == (IUnknown*)1 && time == 2.5 && iid == (_GUID*)3 && dispidMethod == 4 && wFlags == 5
          && cArgs == 6 && pDispParams == (tagVARIANT*)7 && pvarResult == (tagVARIANT*)8 && puArgErr == (short*)9 && bStream == 10;
    *phr = g_result;
}
int main()
{
    InitializeCriticalSection(&Lock()); CCmdQueue* q = (CCmdQueue*)g_mem; CDeferredCommand* cmd = (CDeferredCommand*)1;
#define NEW q->CCmdQueue::New(&cmd, (IUnknown*)1, 2.5, (_GUID*)3, 4, 5, 6, (tagVARIANT*)7, (tagVARIANT*)8, (short*)9, 10)
    g_null = 1;
    CHECK(NEW == (long)0x8007000E && cmd == 0 && g_ctor == 0);
    g_null = 0;
    CHECK(NEW == 0 && cmd != 0 && g_ctor == 1 && g_args);
    g_result = -4; cmd = 0;
    CHECK(NEW == -4 && cmd != 0 && g_ctor == 2);                                // the constructor's result comes back with the command
    CHECK(Free(&Lock()));
    if (g_fail) return 1;
    printf("00caf680_TEST PASS\n");
    return 0;
}

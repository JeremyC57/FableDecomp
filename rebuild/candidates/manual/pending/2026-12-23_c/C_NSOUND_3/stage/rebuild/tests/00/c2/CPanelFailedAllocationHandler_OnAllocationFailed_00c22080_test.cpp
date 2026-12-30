// Behaviour test of 0x00C22080, run on the object of the row: the first idle buffer, else the first busy one unless it covers the key, is detached, released and deleted: 1; none: 0
#define ROW "00c22080"
#include <stdio.h>
#include <string.h>
#include <stddef.h>
static int g_bad;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
static char g_log[256]; static void Step(const char* s) { strcat(g_log, s); }
#define ORDER(s) do { CHECK(strcmp(g_log, s) == 0); if (strcmp(g_log, s)) printf("order %s\n", g_log); g_log[0] = 0; } while (0)
static long W(const void* p, unsigned offset) { return *(const long*)((const char*)p + offset); }
static float F(const void* p, unsigned offset) { return *(const float*)((const char*)p + offset); }
// the stack below every call of the row's function is filled with 0x5A: a start value that it does not store is noticed
static char g_dirt; static void FillStack() { char b[4096]; memset(b, 0x5a, sizeof b); g_dirt = b[77]; } static void (*Fill)() = FillStack; template <class P> static P Dirty(P p) { Fill(); return p; }
// a callee that throws before the function has set its first exception state: the exception has to come through and nothing may be destroyed
static int g_throw; static void Throw() { if (g_throw) { g_throw = 0; throw 1; } }
#define THROWS(call) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(""); } while (0)
typedef void* (__fastcall* SLOT)(void* self, int, void* argument); static void* __fastcall Wrong(void*, int, void*) { CHECK(!"another slot of the class table"); return 0; }
struct Table { SLOT slot[24]; Table() { for (int i = 0; i < 24; ++i) slot[i] = Wrong; } };
struct CSoundEventManager; static long g_h[3], g_m[0x890 / 4]; static char g_b[2][0x2c]; static Table g_t[2]; static bool g_has[2], g_covers; struct CStreamBuffer { bool Covers(long); void Release(CSoundEventManager*); ~CStreamBuffer(); }; struct CSoundEventManager { void DetachBuffer(CStreamBuffer*); }; class CPanelFailedAllocationHandler { public: virtual ~CPanelFailedAllocationHandler() { } virtual int HandleFailedAllocation(long); };
static void Who(const void* b, const char* a, const char* c) { CHECK(b == g_b[0] || b == g_b[1]); Step(b == g_b[0] ? a : c); } bool CStreamBuffer::Covers(long key) { CHECK((void*)this == g_b[1] && key == 77); Step("c"); return g_covers; } void CSoundEventManager::DetachBuffer(CStreamBuffer* b) { CHECK((void*)this == g_m); Who(b, "t0", "t1"); } void CStreamBuffer::Release(CSoundEventManager* m) { CHECK((void*)m == g_m); Who(this, "r0", "r1"); } CStreamBuffer::~CStreamBuffer() { Who(this, "~0", "~1"); } void __cdecl operator delete(void* p) { Who(p, "d0", "d1"); }
static void* __fastcall Idle(void* self) { CHECK(self == g_m + 0x2b4 / 4); Step("i"); return g_has[0] ? g_b[0] : 0; } static void* __fastcall Busy(void* self) { CHECK(self == g_m + 0x2e4 / 4); Step("b"); return g_has[1] ? g_b[1] : 0; }
int main()
{
    g_h[1] = (long)g_m; g_h[2] = 77; *(void**)(g_m + 0x2b4 / 4) = &g_t[0]; *(void**)(g_m + 0x2e4 / 4) = &g_t[1]; g_t[0].slot[11] = (SLOT)Idle; g_t[1].slot[11] = (SLOT)Busy; CPanelFailedAllocationHandler* h = (CPanelFailedAllocationHandler*)g_h;
    CHECK(Dirty(h)->CPanelFailedAllocationHandler::HandleFailedAllocation(9) == 0); ORDER("ib"); g_has[1] = true; g_covers = true; CHECK(Dirty(h)->CPanelFailedAllocationHandler::HandleFailedAllocation(9) == 0); ORDER("ibc"); g_covers = false; CHECK(Dirty(h)->CPanelFailedAllocationHandler::HandleFailedAllocation(9) == 1); ORDER("ibct1r1~1d1"); g_has[0] = true; CHECK(Dirty(h)->CPanelFailedAllocationHandler::HandleFailedAllocation(9) == 1); ORDER("it0r0~0d0");
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("00c22080_TEST FAIL\n"); return 1; }
    printf("00c22080_TEST PASS\n");
    return 0;
}

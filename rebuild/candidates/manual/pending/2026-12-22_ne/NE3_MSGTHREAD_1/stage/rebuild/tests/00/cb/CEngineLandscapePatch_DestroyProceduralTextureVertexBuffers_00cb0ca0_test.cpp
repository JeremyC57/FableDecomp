// Behaviour test for CGenericList<CMsg>::~CGenericList (0x00CB0CA0); runs the unit's own code: ~CBaseList once on the same object, nothing else.
#include <cstdio>
#define dllimport                                      // the system calls are the ones below
#define WaitForSingleObject Test_WaitForSingleObject
#define CloseHandle Test_CloseHandle
#define DeleteCriticalSection Test_DeleteCriticalSection
#include "../src/compiled/00/cb/CEngineLandscapePatch_DestroyProceduralTextureVertexBuffers_00cb0ca0.cpp"      // the row's own code
#undef dllimport
struct SNode { SNode* next; void* message; };
static long g_step, g_wait, g_closes, g_all, g_lock, g_list, g_deletes; static unsigned long g_ms; static void* g_waited; static void* g_closed[4]; static void* g_freed[8]; static long g_allAt, g_listAt;
extern "C" unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long ms) { g_wait = ++g_step; g_waited = handle; g_ms = ms; return 0; }
extern "C" long __stdcall CloseHandle(void* handle) { ++g_step; g_closed[g_closes++ & 3] = handle; return 1; }
extern "C" void __stdcall DeleteCriticalSection(CRITICAL_SECTION*) { g_lock = ++g_step; }
void* CBaseList::GetNextI(POSITION& rp) const { SNode* n = reinterpret_cast<SNode*>(rp); rp = reinterpret_cast<POSITION>(n->next); return n->message; }
void CBaseList::RemoveAll() { g_all = ++g_step; g_allAt = reinterpret_cast<long>(this); }
CBaseList::CNodeCache::~CNodeCache() { }
CBaseList::~CBaseList() { g_list = ++g_step; g_listAt = reinterpret_cast<long>(this); }
void __cdecl operator delete(void* p) { ++g_step; g_freed[g_deletes++ & 7] = p; }
#define CHECK(e) if (!(e)) { std::printf("00cb0ca0 FAIL: %s\n", #e); return 1; }
int main()
{
    static long list[8]; g_step = 0;
    reinterpret_cast<CGenericList<CMsg>*>(list + 1)->CGenericList<CMsg>::~CGenericList();
    CHECK(g_list == 1 && g_step == 1 && g_listAt == reinterpret_cast<long>(list + 1));
    std::printf("PASS_00cb0ca0\n");
    return 0;
}

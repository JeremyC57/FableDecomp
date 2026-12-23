import glob
def tp(a): g=glob.glob('rebuild/tests/*/*/*_%s_test.cpp'%a); assert len(g)==1,(a,g); return g[0]
def src(a): g=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a); assert len(g)==1; return g[0][len('rebuild/'):]
C='#define CHECK(e) if (!(e)) { std::printf("%s FAIL: %%s\\n", #e); return 1; }\n'
COMMON='''#include <cstdio>
#define dllimport                                      // the system calls are the ones below
#define WaitForSingleObject Test_WaitForSingleObject
#define CloseHandle Test_CloseHandle
#define DeleteCriticalSection Test_DeleteCriticalSection
#include "../%s"      // the row's own code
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
'''
open(tp('00cb0f10'),'w').write('''// Behaviour test for CMsgThread::~CMsgThread (0x00CB0F10); runs the row's own code: wait for the thread and close it, free every message in
// the queue, empty the queue, close the semaphore, then the members' destructors (the lock, the list).
'''+COMMON%src('00cb0f10')+C%'00cb0f10'+'''int main()
{
    static long thread[17]; long a, b, c, handle, event;
    SNode n3 = { 0, &c }, n2 = { &n3, &b }, n1 = { &n2, &a };
    thread[2] = reinterpret_cast<long>(&handle); thread[3] = reinterpret_cast<long>(&n1); thread[15] = reinterpret_cast<long>(&event);
    CMsgThread* p = reinterpret_cast<CMsgThread*>(thread);
    p->CMsgThread::~CMsgThread();
    CHECK(g_wait == 1 && g_waited == &handle && g_ms == 0xFFFFFFFF && g_closed[0] == &handle);
    CHECK(g_deletes == 3 && g_freed[0] == &a && g_freed[1] == &b && g_freed[2] == &c);
    CHECK(g_all == 6 && g_allAt == reinterpret_cast<long>(thread + 3) && g_closes == 2 && g_closed[1] == &event);
    CHECK(g_lock == 8 && g_list == 9 && g_step == 9);
    g_step = g_wait = g_closes = g_deletes = g_all = 0; thread[2] = thread[3] = thread[15] = 0;   // no thread, no message, no semaphore
    p->CMsgThread::~CMsgThread();
    CHECK(g_wait == 0 && g_closes == 0 && g_deletes == 0 && g_all == 1 && g_lock == 2 && g_list == 3 && g_step == 3);
    std::printf("00cb0f10_TEST PASS\\n");
    return 0;
}
''')
open(tp('00cb0ca0'),'w').write('''// Behaviour test for CGenericList<CMsg>::~CGenericList (0x00CB0CA0); runs the unit's own code: ~CBaseList once on the same object, nothing else.
'''+COMMON%src('00cb0ca0')+C%'00cb0ca0'+'''int main()
{
    static long list[8]; g_step = 0;
    reinterpret_cast<CGenericList<CMsg>*>(list + 1)->CGenericList<CMsg>::~CGenericList();
    CHECK(g_list == 1 && g_step == 1 && g_listAt == reinterpret_cast<long>(list + 1));
    std::printf("PASS_00cb0ca0\\n");
    return 0;
}
''')

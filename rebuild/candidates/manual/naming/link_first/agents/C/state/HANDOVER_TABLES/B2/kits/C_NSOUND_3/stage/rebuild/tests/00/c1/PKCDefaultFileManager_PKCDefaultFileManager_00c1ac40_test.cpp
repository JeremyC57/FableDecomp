// Behaviour test of 0x00C1AC40, run on the object of the row: the parts in their order, 40 places in the queue, the unit size at +0x84; the thread gets the manager; a missing thread is reported; 20 ms of sleep at the end
#include <new>
#define ROW "00c1ac40"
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
static int g_fuse, g_text; static void Fuse() { if (g_fuse && !--g_fuse) throw 2; }   // the callee at which the fuse has burnt down throws
static int Cnt(char c) { int n = 0; for (const char* p = g_log; *p; ++p) n += *p == c; return n; }
#define SWEEP(call, gone, most) do { int k = 1; for (; k <= most; ++k) { int caught = 0; g_log[0] = 0; g_fuse = k; try { call; } catch (int) { caught = 1; } if (g_fuse) { g_fuse = 0; break; } if (!caught || !(gone)) printf("throw at callee %d, log %s\n", k, g_log); CHECK(caught && (gone)); } CHECK(k > 2); g_log[0] = 0; } while (0)
// the first, second .. destructor of a lock or a text on the way throws when it is through: nothing is destroyed twice, everything else goes
static int g_late; static void Late() { if (g_late && !--g_late) throw 3; }
#define LATE(call, gone) do { int k = 1; for (;; ++k) { int caught = 0; g_log[0] = 0; g_late = k; try { call; } catch (int) { caught = 1; } if (g_late) { g_late = 0; break; } if (!caught || !(gone)) printf("throw in destructor %d, log %s\n", k, g_log); CHECK(caught && (gone)); } CHECK(k > 1); g_log[0] = 0; } while (0)
// a callee that throws before the function has set its first exception state: the exception has to come through and nothing may be destroyed
static int g_throw; static void Throw() { if (g_throw) { g_throw = 0; throw 1; } }
#define THROWS(call) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(""); } while (0)
static char g_empty[1]; char* _afxPchNil = g_empty; static char g_line[400]; static int g_hooks, g_breaks, g_freed;
class CString { public: char* m_pchData; CString() : m_pchData(_afxPchNil) { } ~CString(); CString& __fastcall operator<<(const char* text); CString& __fastcall operator<<(long value); CString& __fastcall operator<<(unsigned long value); };
static void Add(CString* s, const char* t) { g_text = 1; if (s->m_pchData == _afxPchNil) { g_line[0] = 0; s->m_pchData = g_line; } strcat(g_line, t); }
CString::~CString() { ++g_freed; CHECK(g_text == 1 && m_pchData == g_line); g_text = 0; Late(); }
CString& __fastcall CString::operator<<(const char* text) { Add(this, text); Fuse(); return *this; }
CString& __fastcall CString::operator<<(long value) { char b[16]; sprintf(b, "%ld", value); Add(this, b); Fuse(); return *this; }
CString& __fastcall CString::operator<<(unsigned long value) { char b[16]; sprintf(b, "%lu", value); Add(this, b); Fuse(); return *this; }
struct CDebugBreak { CDebugBreak(); }; CDebugBreak::CDebugBreak() { ++g_breaks; Fuse(); }
static void __fastcall Sink(const char* text) { ++g_hooks; CHECK(text == g_line); CHECK(!g_breaks); Fuse(); }
void (__fastcall* g_pfnAssertHook)(const char* text) = Sink;
#define UNW(call, order) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(order); } while (0)   // an exception on the way: what lives is destroyed
extern "C" { __declspec(dllimport) char* __stdcall GetModuleHandleA(const char*); __declspec(dllimport) void* __stdcall GetProcAddress(void*, const char*); __declspec(dllimport) int __stdcall VirtualProtect(void*, unsigned long, unsigned long, unsigned long*); }
static void Hook(const char* name, void* to)
{
    char* base = GetModuleHandleA(0); void* from = GetProcAddress(GetModuleHandleA("KERNEL32.dll"), name); char* pe = base + *(long*)(base + 0x3c); int n = 0;
    for (char* d = base + *(long*)(pe + 24 + 104); *(long*)(d + 12); d += 20) for (void** s = (void**)(base + *(long*)(d + 16)); *s; ++s) if (*s == from) { unsigned long old; VirtualProtect(s, 4, 4, &old); *s = to; ++n; }
    CHECK(n > 0);
}
static long g_f[0x8c / 4]; class PKCCriticalSection { public: PKCCriticalSection(); ~PKCCriticalSection(); }; class PKCSemaphore { public: PKCSemaphore(long, long); ~PKCSemaphore(); }; struct SFileRequest; template<class T> class PKCQueue; template<class T> class PKCStaticQueue { public: PKCStaticQueue(long); ~PKCStaticQueue(); }; template<class T> class PKCMailbox { public: PKCMailbox(PKCQueue<T>*, long); };
class CMapNodeAllocator { public: virtual void Free(void*); virtual void* Allocate(); }; void CMapNodeAllocator::Free(void*) { } void* CMapNodeAllocator::Allocate() { return (void*)0x77; } class PKCTRRedblackMap { public: PKCTRRedblackMap(CMapNodeAllocator*); }; class CRequestQueue { public: ~CRequestQueue(); }; CRequestQueue::~CRequestQueue() { CHECK((void*)this == g_f + 17); Step("Q"); } class CAudioFile; void __cdecl operator delete(void*) { }
class PKCDefaultFileManager { public: PKCDefaultFileManager(unsigned long); virtual CAudioFile* Open(const unsigned short*); virtual ~PKCDefaultFileManager(); static unsigned long __stdcall ThreadProc(void*); }; CAudioFile* PKCDefaultFileManager::Open(const unsigned short*) { Fuse(); Step("O"); return 0; } PKCDefaultFileManager::~PKCDefaultFileManager() { } unsigned long __stdcall PKCDefaultFileManager::ThreadProc(void*) { return 0; }
PKCCriticalSection::PKCCriticalSection() { Fuse(); CHECK((void*)this == g_f + 1); Step("l"); } PKCCriticalSection::~PKCCriticalSection() { if ((void*)this == g_f + 22) Step("B"); else { CHECK((void*)this == g_f + 1); Step("E"); } } PKCTRRedblackMap::PKCTRRedblackMap(CMapNodeAllocator* a) { Fuse(); CHECK((void*)this == g_f + 8 && (void*)a == g_f + 7); Step("t"); }
template<> PKCStaticQueue<SFileRequest>::PKCStaticQueue(long n) { Fuse(); CHECK((void*)this == g_f + 17 && n == 40); Step("q"); } template<> PKCStaticQueue<SFileRequest>::~PKCStaticQueue() { CHECK((void*)this == g_f + 17); Step("K"); } template<> PKCMailbox<SFileRequest>::PKCMailbox(PKCQueue<SFileRequest>* q, long n) { Fuse(); CHECK((void*)this == g_f + 22 && (void*)q == g_f + 17 && n == 40); Step("m"); } PKCSemaphore::PKCSemaphore(long a, long b) { Fuse(); CHECK((void*)this == g_f + 30 && a == 0 && b == 1); Step("s"); Throw(); } PKCSemaphore::~PKCSemaphore() { Step("S"); }
static void* g_thread; static void* __stdcall Thread(void* sec, unsigned long stack, unsigned long (__stdcall* f)(void*), void* arg, unsigned long flags, unsigned long* id) { Fuse(); CHECK(!sec && stack == 0x3000 && f == PKCDefaultFileManager::ThreadProc && arg == g_f && !flags && !id && g_f[33] == 4096 && !g_f[32]); Step("T"); return g_thread; } static void __stdcall MySleep(unsigned long ms) { Fuse(); CHECK(ms == 20); Step("z"); }
int main()
{
    Hook("CreateThread", Thread); Hook("Sleep", MySleep); g_thread = (void*)0x99; memset(g_f, 0x55, sizeof g_f); void* p = new (Dirty((void*)g_f)) PKCDefaultFileManager(4096); CHECK(p == g_f); ORDER("ltqmsTz"); CHECK(g_f[31] == 0x99 && !g_f[32] && g_f[33] == 4096 && g_f[34] == 0x55555555 && !g_breaks); ((PKCDefaultFileManager*)g_f)->Open(0); ORDER("O"); CHECK(((CMapNodeAllocator*)(g_f + 7))->Allocate() == (void*)0x77);
    g_thread = 0; new (Dirty((void*)g_f)) PKCDefaultFileManager(4096); ORDER("ltqmsTz"); CHECK(g_breaks == 1 && g_hooks == 1 && g_freed == 1 && !strcmp(g_line, ".\\PKCDefaultFileManager.cpp(234) : Could not create thread\n")); g_breaks = 0; g_pfnAssertHook = 0; new (Dirty((void*)g_f)) PKCDefaultFileManager(4096); CHECK(g_breaks == 1 && g_hooks == 1); UNW(new (Dirty((void*)g_f)) PKCDefaultFileManager(4096), "ltqmsQE");
    g_thread = (void*)0x99; new (Dirty((void*)g_f)) PKCDefaultFileManager(4096); { long own = g_f[0]; int caught = 0; g_fuse = 1; try { new (Dirty((void*)g_f)) PKCDefaultFileManager(4096); } catch (int) { caught = 1; } CHECK(caught && g_f[0] != own); }   // the first member throws: the table of the base stands in the object again
    g_pfnAssertHook = Sink; g_thread = 0; SWEEP((g_breaks = 0, new (Dirty((void*)g_f)) PKCDefaultFileManager(4096)), !g_text && Cnt('l') == Cnt('E') && Cnt('q') - Cnt('m') == Cnt('K') && Cnt('m') == Cnt('Q') && Cnt('s') == Cnt('S'), 40); LATE((g_breaks = 0, new (Dirty((void*)g_f)) PKCDefaultFileManager(4096)), !g_text && Cnt('l') == Cnt('E') && Cnt('q') - Cnt('m') == Cnt('K') && Cnt('m') == Cnt('Q') && Cnt('s') == Cnt('S'));
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("00c1ac40_TEST FAIL\n"); return 1; }
    printf("00c1ac40_TEST PASS\n");
    return 0;
}

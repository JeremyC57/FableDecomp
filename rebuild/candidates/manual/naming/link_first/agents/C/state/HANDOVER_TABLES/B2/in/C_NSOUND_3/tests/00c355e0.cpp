// Behaviour test of 0x00C355E0, run on the object of the row: the worker is kept, the semaphore made, the thread started on PKCThreadProc with stack size and priority of the parameters or with none; a failure is reported
#include <new>
#define ROW "00c355e0"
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
static char g_dirt; static void Fill() { char b[4096]; memset(b, 0x5a, sizeof b); g_dirt = b[77]; } template <class P> static P Dirty(P p) { Fill(); return p; }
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
static int g_early;
#define EARLY(call, order) do { int caught = 0; g_log[0] = 0; g_early = 1; try { call; } catch (int) { caught = 1; } g_early = 0; CHECK(caught); ORDER(order); } while (0)   // the first call throws: nothing lives yet
extern "C" { __declspec(dllimport) char* __stdcall GetModuleHandleA(const char*); __declspec(dllimport) void* __stdcall GetProcAddress(void*, const char*); __declspec(dllimport) int __stdcall VirtualProtect(void*, unsigned long, unsigned long, unsigned long*); }
static void Hook(const char* name, void* to)
{
    char* base = GetModuleHandleA(0); void* from = GetProcAddress(GetModuleHandleA("KERNEL32.dll"), name); char* pe = base + *(long*)(base + 0x3c); int n = 0;
    for (char* d = base + *(long*)(pe + 24 + 104); *(long*)(d + 12); d += 20) for (void** s = (void**)(base + *(long*)(d + 16)); *s; ++s) if (*s == from) { unsigned long old; VirtualProtect(s, 4, 4, &old); *s = to; ++n; }
    CHECK(n > 0);
}
class PKCSemaphore { public: PKCSemaphore(long, long); ~PKCSemaphore(); }; struct SThreadParams_00c355e0 { unsigned long stack; long priority; }; struct CWorkerThread_00c355e0 { CWorkerThread_00c355e0(void*, const SThreadParams_00c355e0*); }; static long g_p[5]; PKCSemaphore::PKCSemaphore(long a, long b) { Fuse(); CHECK((void*)this == g_p + 2 && a == 0 && b == 1 && !g_p[1]); Step("s"); if (g_early) throw 1; } PKCSemaphore::~PKCSemaphore() { CHECK((void*)this == g_p + 2); Step("S"); } unsigned long __stdcall PKCThreadProc(void*) { return 0; }
static void* g_thread; static unsigned long g_stack; static void* __stdcall Thread(void* sec, unsigned long stack, unsigned long (__stdcall* f)(void*), void* arg, unsigned long flags, unsigned long* id) { Fuse(); CHECK(!sec && f == PKCThreadProc && arg == g_p && !flags && !id); g_stack = stack; Step("t"); return g_thread; } static int __stdcall Prio(void* t, long p) { Fuse(); CHECK(t == g_thread && p == -2); Step("p"); return 1; } static void __fastcall Out(const char*) { Throw(); }
int main()
{
    Hook("CreateThread", Thread); Hook("SetThreadPriority", Prio); g_thread = (void*)0x99; memset(g_p, 0x55, sizeof g_p); SThreadParams_00c355e0 q = { 0x4000, -2 }; void* w = (void*)0x1234; CHECK(new (Dirty((void*)g_p)) CWorkerThread_00c355e0(w, &q) == (void*)g_p); ORDER("stp"); CHECK(g_stack == 0x4000 && g_p[0] == 0x1234 && g_p[1] == 0x99 && g_p[3] == 0x55555555 && !g_breaks);
    new (Dirty((void*)g_p)) CWorkerThread_00c355e0(w, 0); ORDER("st"); CHECK(!g_stack); q.priority = 0; new (Dirty((void*)g_p)) CWorkerThread_00c355e0(w, &q); ORDER("st"); CHECK(g_stack == 0x4000); g_thread = 0; new (Dirty((void*)g_p)) CWorkerThread_00c355e0(w, 0); ORDER("st"); CHECK(!g_p[1] && g_breaks == 1 && g_hooks == 1 && g_freed == 1 && !strcmp(g_line, ".\\PKCThreadManager.cpp(23) : Problems starting thread\n"));
    g_pfnAssertHook = Out; g_freed = 0; EARLY(new (Dirty((void*)g_p)) CWorkerThread_00c355e0(w, 0), "s"); UNW(new (Dirty((void*)g_p)) CWorkerThread_00c355e0(w, 0), "stS"); CHECK(g_freed == 1); g_pfnAssertHook = 0; g_breaks = 0; new (Dirty((void*)g_p)) CWorkerThread_00c355e0(w, 0); CHECK(g_breaks == 1 && g_hooks == 1);
    g_pfnAssertHook = Sink; g_thread = 0; SWEEP((g_breaks = 0, new (Dirty((void*)g_p)) CWorkerThread_00c355e0(w, 0)), !g_text && Cnt('s') == Cnt('S'), 40); LATE((g_breaks = 0, new (Dirty((void*)g_p)) CWorkerThread_00c355e0(w, 0)), !g_text && Cnt('s') == Cnt('S'));
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("00c355e0_TEST FAIL\n"); return 1; }
    printf("00c355e0_TEST PASS\n");
    return 0;
}

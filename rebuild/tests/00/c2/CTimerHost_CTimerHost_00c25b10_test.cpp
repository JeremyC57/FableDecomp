// Behaviour test of 0x00C25B10, run on the object of the row: the timer part gets rate, word and target, a thread is made on the host with the parameters handed in; without memory the failure is reported, a throwing thread gives its memory back
#include <new>
#define ROW "00c25b10"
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
static char g_dirt; static void FillStack() { char b[4096]; memset(b, 0x5a, sizeof b); g_dirt = b[77]; } static void (*g_fill)() = FillStack;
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
struct PKCThreadParams; class PKCThreadManager { public: PKCThreadManager(void*, const PKCThreadParams*); }; struct PKCTimerTarget; struct PKCTimerManager { PKCTimerManager(float, long, PKCTimerTarget*); virtual void ThreadMain(); long word[4]; };
class CTimerHost { public: PKCTimerManager m_timer; long thread; CTimerHost(float, long, PKCTimerTarget*, const PKCThreadParams*); };
static long g_mem[3]; static int g_fail, g_early; static unsigned g_size; void* __cdecl operator new(unsigned int n) { Fuse(); g_size = n; Step("n"); return g_fail ? 0 : g_mem; } void __cdecl operator delete(void* p) { CHECK(p == g_mem); Step("d"); }
static long g_t[4]; void PKCTimerManager::ThreadMain() { } PKCTimerManager::PKCTimerManager(float r, long a, PKCTimerTarget* t) { if (g_early) throw 1; Fuse(); g_t[0] = (long)this; g_t[1] = *(long*)&r; g_t[2] = a; g_t[3] = (long)t; for (int i = 0; i < 4; ++i) word[i] = 0x66; Step("m"); }
static long g_p[3]; PKCThreadManager::PKCThreadManager(void* o, const PKCThreadParams* p) { Fuse(); g_p[0] = (long)this; g_p[1] = (long)o; g_p[2] = (long)p; CHECK(((long*)o)[5] == 0); Step("t"); }
static long g_raw[8]; static CTimerHost* Make(float r, long a, long t, long p) { memset(g_raw, 0x55, sizeof g_raw); g_breaks = 0; g_fill(); return new (g_raw) CTimerHost(r, a, (PKCTimerTarget*)t, (const PKCThreadParams*)p); }
int main()
{
    CHECK((void*)Make(50.0f, 7, 0x1230, 0x4560) == g_raw); ORDER("mnt"); CHECK(g_t[0] == (long)g_raw && F(g_t, 4) == 50.0f && g_t[2] == 7 && g_t[3] == 0x1230); CHECK(g_size == 12 && g_p[0] == (long)g_mem && g_p[1] == (long)g_raw && g_p[2] == 0x4560);
    CHECK(g_raw[4] == 0x66 && g_raw[5] == (long)g_mem && g_raw[6] == 0x55555555 && g_raw[7] == 0x55555555 && !g_breaks && !g_hooks);
    g_fail = 1; Make(25.0f, 3, 0x1234, 0); ORDER("mn"); CHECK(F(g_t, 4) == 25.0f && g_t[2] == 3 && g_raw[5] == 0 && g_raw[6] == 0x55555555 && g_breaks == 1 && g_hooks == 1 && g_freed == 1 && !strcmp(g_line, ".\\PKCTimerManager.cpp(10) : EMEM\n"));
    g_pfnAssertHook = 0; Make(1.0f, 2, 3, 4); ORDER("mn"); CHECK(g_hooks == 1 && g_breaks == 1 && g_freed == 2); g_pfnAssertHook = Sink;
    SWEEP(Make(1.0f, 2, 3, 4), !g_text && !Cnt('d'), 40); LATE(Make(1.0f, 2, 3, 4), !g_text && !Cnt('d'));
    g_fail = 0; SWEEP(Make(1.0f, 2, 3, 4), !g_text && Cnt('n') == Cnt('d'), 40);   // the thread that throws gives its memory back
    { int last = 0; g_early = 1; try { Make(1.0f, 2, 3, 4); } catch (int) { last = 1; } g_early = 0; CHECK(last); ORDER(""); }
    { int last = 0; g_fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("00c25b10_TEST FAIL\n"); return 1; }
    printf("00c25b10_TEST PASS\n");
    return 0;
}

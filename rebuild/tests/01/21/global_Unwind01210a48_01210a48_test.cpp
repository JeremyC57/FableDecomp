// Behaviour test of 0x00C08AE0, the parent of the unwind row 0x01210A48, run on the object of the row: every question under the lock, 100 ms of sleep without it, until the player at +0x60 has finished; without a player one round
#define ROW "01210a48"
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
class PKCCriticalSection { public: PKCCriticalSection(); ~PKCCriticalSection(); long m_words[6]; }; PKCCriticalSection::PKCCriticalSection() { } PKCCriticalSection::~PKCCriticalSection() { }
class PKCProtectionInstance { public: PKCProtectionInstance(PKCCriticalSection* lock); ~PKCProtectionInstance(); long m_words[2]; };
PKCCriticalSection g_soundSystemLock; static int g_depth;
PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* lock) { Fuse(); CHECK(lock == &g_soundSystemLock); ++g_depth; m_words[0] = 0x4c4f434b; Step("L"); } PKCProtectionInstance::~PKCProtectionInstance() { CHECK(m_words[0] == 0x4c4f434b); --g_depth; Step("U"); Late(); }
#define UNW(call, order) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(order); } while (0)   // an exception on the way: what lives is destroyed
extern "C" { __declspec(dllimport) char* __stdcall GetModuleHandleA(const char*); __declspec(dllimport) void* __stdcall GetProcAddress(void*, const char*); __declspec(dllimport) int __stdcall VirtualProtect(void*, unsigned long, unsigned long, unsigned long*); }
static void Hook(const char* name, void* to)
{
    char* base = GetModuleHandleA(0); void* from = GetProcAddress(GetModuleHandleA("KERNEL32.dll"), name); char* pe = base + *(long*)(base + 0x3c); int n = 0;
    for (char* d = base + *(long*)(pe + 24 + 104); *(long*)(d + 12); d += 20) for (void** s = (void**)(base + *(long*)(d + 16)); *s; ++s) if (*s == from) { unsigned long old; VirtualProtect(s, 4, 4, &old); *s = to; ++n; }
    CHECK(n > 0);
}
class CSoundPlayer { public: bool IsFinished(); }; struct CSoundSystem { void WaitForMusic(); }; static long g_s[0x84 / 4], g_p[6]; static int g_left;
bool CSoundPlayer::IsFinished() { Fuse(); CHECK((void*)this == g_p && g_depth == 1); Step("?"); Throw(); return g_left-- <= 0; }
static void __stdcall MySleep(unsigned long ms) { Fuse(); CHECK(ms == 100 && g_depth == 0); Step("z"); }
int main()
{
    Hook("Sleep", MySleep); CSoundSystem* s = (CSoundSystem*)g_s; for (int i = 0; i < 0x84 / 4; ++i) g_s[i] = 0x7000 + i; g_s[0x18] = 0; Dirty(s)->WaitForMusic(); ORDER("LUz");
    g_s[0x18] = (long)g_p; Dirty(s)->WaitForMusic(); ORDER("L?Uz"); g_left = 2; Dirty(s)->WaitForMusic(); ORDER("L?UzL?UzL?Uz"); UNW(Dirty(s)->WaitForMusic(), "L?U"); CHECK(!g_depth);
    SWEEP(Dirty(s)->WaitForMusic(), !g_depth, 40); LATE(Dirty(s)->WaitForMusic(), !g_depth);
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("01210a48_TEST FAIL\n"); return 1; }
    printf("01210a48_TEST PASS\n");
    return 0;
}

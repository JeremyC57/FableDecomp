// Behaviour test of 0x00C10DD0, run on the object of the row: the lock is held around the call and the two bits; then the first function of the object at +0x64 of the owner runs, if there is one
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE
#include "libpk/CSoundEventManager.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;
#define ROW "00c10dd0"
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
PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* lock) { Fuse(); CHECK(lock == &g_soundSystemLock); Step("L"); }
PKCProtectionInstance::~PKCProtectionInstance() { Step("U"); Late(); }
PKCCriticalSection::PKCCriticalSection() { } PKCCriticalSection::~PKCCriticalSection() { } PKCCriticalSection g_soundSystemLock; static float g_curve; void __stdcall SetRolloffCurve(float curve) { Fuse(); g_curve = curve; Step("c"); }
static long g_m[0x890 / 4], g_o[0x70 / 4]; static long g_flags; struct CPoked { virtual void Poke(); }; void CPoked::Poke() { Fuse(); g_flags = g_m[0x7c8 / 4]; Step("p"); } static CPoked g_poked;
int main()
{
    CSoundEventManager* m = (CSoundEventManager*)g_m; g_m[1] = (long)g_o; g_m[0x7c8 / 4] = 0x18;
    CHECK(Dirty(m)->CSoundEventManager::SetRolloffCurve(0.75f) == 0); ORDER("LcU"); CHECK(g_curve == 0.75f && g_m[0x7c8 / 4] == 0x1e);
    g_o[0x64 / 4] = (long)&g_poked; g_m[0x7c8 / 4] = 1; CHECK(Dirty(m)->CSoundEventManager::SetRolloffCurve(2.5f) == 0); ORDER("LcpU"); CHECK(g_curve == 2.5f && g_flags == 7 && g_m[0x7c8 / 4] == 7);
    SWEEP(m->CSoundEventManager::SetRolloffCurve(0.75f), Cnt('L') == Cnt('U'), 40); LATE(m->CSoundEventManager::SetRolloffCurve(0.75f), Cnt('L') == Cnt('U'));
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("00c10dd0_TEST FAIL\n"); return 1; }
    printf("00c10dd0_TEST PASS\n");
    return 0;
}

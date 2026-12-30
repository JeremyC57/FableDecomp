// Behaviour test of 0x00C14DD0, run on the object of the row: under the lock: the atmospheres, the maps at +8, the instances at +0x0C; the count at +0x70 goes up by one
#define ROW "00c14dd0"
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
struct CNavigatorSwitch { void SendStateAndReset(); }; class CInstanceRegistry { public: void Update(); }; class PKCDeferredBank { public: void UpdateAtmospheres(); void Advance(); }; static long g_s[0xa4 / 4], g_r[4], g_i[4];
void PKCDeferredBank::UpdateAtmospheres() { Fuse(); CHECK((void*)this == g_s && g_depth == 1); Step("a"); Throw(); } void CNavigatorSwitch::SendStateAndReset() { Fuse(); CHECK((void*)this == g_r && g_depth == 1); Step("r"); } void CInstanceRegistry::Update() { Fuse(); CHECK((void*)this == g_i && g_depth == 1); Step("i"); CHECK(g_s[28] == 41); }
int main()
{
    PKCDeferredBank* s = (PKCDeferredBank*)g_s; g_s[2] = (long)g_r; g_s[3] = (long)g_i; g_s[28] = 41; Dirty(s)->Advance(); ORDER("LariU"); for (int i = 0; i < 0xa4 / 4; ++i) CHECK(g_s[i] == (i == 2 ? (long)g_r : i == 3 ? (long)g_i : i == 28 ? 42 : 0)); UNW(Dirty(s)->Advance(), "LaU"); CHECK(g_s[28] == 42 && !g_depth);
    SWEEP((g_s[28] = 41, Dirty(s)->Advance()), !g_depth, 40); LATE((g_s[28] = 41, Dirty(s)->Advance()), !g_depth);
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("00c14dd0_TEST FAIL\n"); return 1; }
    printf("00c14dd0_TEST PASS\n");
    return 0;
}

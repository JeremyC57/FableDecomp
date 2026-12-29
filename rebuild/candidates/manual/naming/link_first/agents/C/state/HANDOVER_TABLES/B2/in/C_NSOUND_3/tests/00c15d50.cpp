// Behaviour test of 0x00C15D50, run on the object of the row: stopped when nothing plays, priming while position or length is not known, else playing with position / length; only the low byte of the answer counts
#define ROW "00c15d50"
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
struct CInstanceManager { bool StartIdleInstances(); void StopAll(); int GetCurrentInfo(long*, long*, long*); }; static long g_s[6], g_i[4];
namespace LHA { class CMusicSystem { public: enum EStatus { E_STATUS_STOPPED, E_STATUS_PRIMING, E_STATUS_PLAYING }; }; }
class CSoundPlayer { public: virtual LHA::CMusicSystem::EStatus GetEngineStatus(float& position); long m_4; void* m_i; }; static int g_answer; static long g_v[3];
int CInstanceManager::GetCurrentInfo(long* position, long* loops, long* length) { Fuse(); CHECK((void*)this == g_i && g_depth == 1); Step("i"); Throw(); *position = g_v[0]; *loops = g_v[1]; *length = g_v[2]; return g_answer; }
static int Ask(CSoundPlayer* s, int answer, long position, long loops, long length, float& f) { g_answer = answer; g_v[0] = position; g_v[1] = loops; g_v[2] = length; int r = Dirty(s)->CSoundPlayer::GetEngineStatus(f); ORDER("LiU"); return r; }
int main()
{
    CSoundPlayer* s = (CSoundPlayer*)g_s; g_s[2] = (long)g_i; float f = 9.0f; CHECK(Ask(s, 0, 1, 2, 4, f) == 0 && f == 9.0f); CHECK(Ask(s, 0x100, 1, 2, 4, f) == 0 && f == 9.0f); CHECK(Ask(s, 1, -1, 2, 4, f) == 1 && f == 9.0f); CHECK(Ask(s, 1, 1, 2, -4, f) == 1 && f == 9.0f);
    CHECK(Ask(s, 1, 1, -1, 4, f) == 2 && f == 0.25f); CHECK(Ask(s, 1, 0, 7, 4, f) == 2 && f == 0.0f); CHECK(Ask(s, 0x101, 3, 7, 2, f) == 2 && f == 1.5f); UNW(Dirty(s)->CSoundPlayer::GetEngineStatus(f), "LiU"); CHECK(!g_depth);
    SWEEP(Dirty(s)->CSoundPlayer::GetEngineStatus(f), !g_depth, 40); LATE(Dirty(s)->CSoundPlayer::GetEngineStatus(f), !g_depth);
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("00c15d50_TEST FAIL\n"); return 1; }
    printf("00c15d50_TEST PASS\n");
    return 0;
}

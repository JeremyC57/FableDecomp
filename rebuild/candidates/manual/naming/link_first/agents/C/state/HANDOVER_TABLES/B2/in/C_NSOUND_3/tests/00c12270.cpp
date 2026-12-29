// Behaviour test of 0x00C12270, run on the object of the row: every event whose buffer at +0xA4 is the argument starts again, under the lock; the count is read again each time
#define ROW "00c12270"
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
#define DEPTH g_depth == 1
struct CSoundEventManager; struct CStreamBuffer; struct CSoundEventStats; class CString;
struct CSoundEvent { long IsActive() const; bool IsPlaying(CSoundEventManager*); void Stop(CSoundEventManager*); void Restart(CSoundEventManager*); void Update(CSoundEventManager*, unsigned long); void CountInto(CSoundEventStats*); CString Describe(CSoundEventManager*); long m_words[0xb4 / 4]; };
template <class T> class PKCFrallocStatic { public: T* Get(unsigned long index); }; static long g_m[0x890 / 4]; static CSoundEvent g_e[5]; static int g_active[5]; static char g_seen[16];
template<> CSoundEvent* PKCFrallocStatic<CSoundEvent>::Get(unsigned long index) { CHECK((void*)this == g_m + 23 && index < (unsigned long)g_m[24] && DEPTH); Throw(); return &g_e[index]; }
static void Seen(const CSoundEvent* e, char what) { char b[3] = { what, (char)('0' + (e - g_e)), 0 }; Step(b); }
struct CSoundEventManager { void DetachBuffer(CStreamBuffer*); }; void CSoundEvent::Restart(CSoundEventManager* m) { Fuse(); CHECK((void*)m == g_m && g_depth == 1); Seen(this, 'r'); if (this == &g_e[2]) g_m[24] = 4; }
int main()
{
    CSoundEventManager* m = (CSoundEventManager*)g_m; CStreamBuffer* b = (CStreamBuffer*)0x1230; Dirty(m)->DetachBuffer(b); ORDER("LU"); g_m[24] = 5; for (int i = 0; i < 5; ++i) for (int k = 0; k < 0xb4 / 4; ++k) g_e[i].m_words[k] = 0x1230; g_e[1].m_words[41] = 0x1234; Dirty(m)->DetachBuffer(b); ORDER("Lr0r2r3U"); g_m[24] = 1; UNW(Dirty(m)->DetachBuffer(b), "LU"); CHECK(!g_depth);
    SWEEP(Dirty(m)->DetachBuffer(b), !g_depth, 40); LATE(Dirty(m)->DetachBuffer(b), !g_depth);
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("00c12270_TEST FAIL\n"); return 1; }
    printf("00c12270_TEST PASS\n");
    return 0;
}

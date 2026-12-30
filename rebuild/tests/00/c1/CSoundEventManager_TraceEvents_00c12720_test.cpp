// Behaviour test of 0x00C12720, run on the object of the row: the events are looked through first, then every active one describes itself; each text is destroyed at once
#define ROW "00c12720"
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
long CSoundEvent::IsActive() const { return g_active[this - g_e]; }
class CString { public: char* m_pchData; CString() : m_pchData((char*)0x51) { } CString(const CString& o) : m_pchData(o.m_pchData) { CHECK(!"a copy"); } ~CString(); }; static int g_live; CString::~CString() { CHECK(m_pchData == (char*)0x51); --g_live; Step("~"); Late(); }
struct CSoundEventManager { void UpdateItems(); void TraceEvents(); }; static long g_count = 4; void CSoundEventManager::UpdateItems() { Fuse(); CHECK((void*)this == g_m && g_depth == 1); Step("i"); g_m[24] = g_count; } CString CSoundEvent::Describe(CSoundEventManager* m) { Fuse(); CHECK((void*)m == g_m && g_depth == 1 && !g_live); ++g_live; Seen(this, 'd'); return CString(); }
int main()
{
    CSoundEventManager* m = (CSoundEventManager*)g_m; g_active[0] = 1; g_active[2] = 0x100; g_active[3] = 1; g_active[4] = 1; Dirty(m)->TraceEvents(); ORDER("Lid0~d2~d3~U"); UNW(Dirty(m)->TraceEvents(), "LiU"); CHECK(!g_depth); g_count = 0; Dirty(m)->TraceEvents(); ORDER("LiU"); CHECK(!g_depth);
    g_count = 4; SWEEP(Dirty(m)->TraceEvents(), !g_live && !g_depth, 40); LATE(Dirty(m)->TraceEvents(), !g_live && !g_depth);
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("00c12720_TEST FAIL\n"); return 1; }
    printf("00c12720_TEST PASS\n");
    return 0;
}

// Behaviour test of 0x00C11CB0, run on the object of the row: every active event of the pool that does not play any more is stopped; the count is read again each time
#define ROW "00c11cb0"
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
// a callee that throws before the function has set its first exception state: the exception has to come through and nothing may be destroyed
static int g_throw; static void Throw() { if (g_throw) { g_throw = 0; throw 1; } }
#define THROWS(call) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(""); } while (0)
#define DEPTH true
struct CSoundEventManager; struct CStreamBuffer; struct CSoundEventStats; class CString;
struct CSoundEvent { long IsActive() const; bool IsPlaying(CSoundEventManager*); void Stop(CSoundEventManager*); void Restart(CSoundEventManager*); void Update(CSoundEventManager*, unsigned long); void CountInto(CSoundEventStats*); CString Describe(CSoundEventManager*); long m_words[0xb4 / 4]; };
template <class T> class PKCFrallocStatic { public: T* Get(unsigned long index); }; static long g_m[0x890 / 4]; static CSoundEvent g_e[5]; static int g_active[5]; static char g_seen[16];
template<> CSoundEvent* PKCFrallocStatic<CSoundEvent>::Get(unsigned long index) { CHECK((void*)this == g_m + 23 && index < (unsigned long)g_m[24] && DEPTH); Throw(); return &g_e[index]; }
static void Seen(const CSoundEvent* e, char what) { char b[3] = { what, (char)('0' + (e - g_e)), 0 }; Step(b); }
long CSoundEvent::IsActive() const { return g_active[this - g_e]; }
struct CSoundEventManager { void UpdateItems(); }; static int g_playing[5]; bool CSoundEvent::IsPlaying(CSoundEventManager* m) { CHECK((void*)m == g_m && g_active[this - g_e]); Seen(this, '?'); return g_playing[this - g_e] != 0; } void CSoundEvent::Stop(CSoundEventManager* m) { CHECK((void*)m == g_m); Seen(this, 's'); if (this == &g_e[3]) g_m[24] = 4; }
int main()
{
    CSoundEventManager* m = (CSoundEventManager*)g_m; Dirty(m)->UpdateItems(); ORDER(""); g_m[24] = 5; g_active[0] = 0x10000; g_active[2] = g_active[3] = g_active[4] = 1; g_playing[2] = 1; Dirty(m)->UpdateItems(); ORDER("?0s0?2?3s3");
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("00c11cb0_TEST FAIL\n"); return 1; }
    printf("00c11cb0_TEST PASS\n");
    return 0;
}

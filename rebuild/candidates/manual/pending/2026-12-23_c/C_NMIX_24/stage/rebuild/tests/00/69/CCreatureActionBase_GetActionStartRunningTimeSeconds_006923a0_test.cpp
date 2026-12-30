// Behaviour test of 0x006923A0, run on the object of the row: the speed of the action times the time of its event, -1 without an animation or an event
#define ROW "006923a0"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int g_bad, g_live;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
// The calls are written down with Did and read back in their order with WAS; END says that none is left.
struct SCall { char What; long A[4]; }; static SCall g_calls[256]; static int g_did, g_read;
static void Did(char what, long a = 0, long b = 0, long c = 0, long d = 0) { SCall x; x.What = what; x.A[0] = a; x.A[1] = b; x.A[2] = c; x.A[3] = d; if (g_did < 256) g_calls[g_did++] = x; }
static void Was(int line, char what, long a = 0, long b = 0, long c = 0, long d = 0)
{
    SCall x = { 0 }; if (g_read < g_did) x = g_calls[g_read]; ++g_read;
    if (x.What != what || x.A[0] != a || x.A[1] != b || x.A[2] != c || x.A[3] != d) { ++g_bad; printf("%s line %d: call %c %lx %lx %lx %lx, not %c %lx %lx %lx %lx\n", ROW, line, x.What ? x.What : '-', x.A[0], x.A[1], x.A[2], x.A[3], what, a, b, c, d); }
}
#define END do { CHECK(g_read == g_did); g_read = g_did = 0; } while (0)
#define WAS Was(__LINE__,
static long& W(void* p, unsigned offset) { return *(long*)((char*)p + offset); }
static float& F(void* p, unsigned offset) { return *(float*)((char*)p + offset); }
// Dirty fills the stack, and heap blocks that it gives back again, with 0x5A before each call of the row's function, so that a start value which is lost shows.
static int g_fill = 0x5A;
static void FillHeap() { static void* p[24][16]; for (int i = 0; i < 24; ++i) for (int k = 0; k < 16; ++k) memset(p[i][k] = malloc(4 * i + 4), 0x5A, 4 * i + 4); for (int n = 0; n < 24 * 16; ++n) free(p[0][n]); }
static void FillRoom() { char room[0x1800]; memset(room, g_fill, sizeof room); FillHeap(); } static void (*Dirty)() = FillRoom;
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();
static long g_index; static float g_speed; static void* g_table[80];
static long __fastcall Index(void* self, int) { Did('7', (long)self); return g_index; }
static float __fastcall Speed(void* self, int) { Did('S', (long)self); return g_speed; }
static bool g_has; static float g_time;
class CCharString; extern const CCharString ACTION_LATEST_START_TIME;
class CCreatureActionBase;
namespace NAnimationEvents { class CManager; }
class CCharString;
class CCreatureActionBase { protected: virtual float GetActionStartRunningTimeSeconds() const;  friend int __cdecl ::main(); };
namespace NAnimationEvents { class CManager { public: float GetEventTimeInSeconds(unsigned long a0, CCharString const & a1) const; public: bool AnimHasEvent(unsigned long a0, CCharString const & a1) const;  friend int __cdecl ::main(); }; }
class CCharString {  public: long v; CCharString() : v(0) { } friend int __cdecl ::main(); };
float NAnimationEvents::CManager::GetEventTimeInSeconds(unsigned long a0, CCharString const & a1) const { Did('t', (long)this, a0, (long)&a1); return g_time; }
bool NAnimationEvents::CManager::AnimHasEvent(unsigned long a0, CCharString const & a1) const { Did('h', (long)this, a0, (long)&a1); return g_has; }
CCharString const ACTION_LATEST_START_TIME;
namespace NAnimationEvents { NAnimationEvents::CManager & __fastcall GetGameEventManager() { Did('m'); return *(NAnimationEvents::CManager*)0x90; } }
int main()
{
    long action[2] = { (long)g_table, 0 }; g_table[7] = (void*)Index; g_table[63] = (void*)Speed; g_index = 5; g_has = true; g_time = 1.5f; g_speed = 4; const CCreatureActionBase* a = (const CCreatureActionBase*)action; long me = (long)action, n = (long)&ACTION_LATEST_START_TIME;
    CHECK((Dirty(), a)->CCreatureActionBase::GetActionStartRunningTimeSeconds() == 6); WAS '7', me); WAS 'm'); WAS 'h', 0x90, 5, n); WAS 'S', me); WAS 't', 0x90, 5, n); END; g_has = false; CHECK((Dirty(), a)->CCreatureActionBase::GetActionStartRunningTimeSeconds() == -1); WAS '7', me); WAS 'm'); WAS 'h', 0x90, 5, n); END;
    g_has = true; g_index = 0; CHECK((Dirty(), a)->CCreatureActionBase::GetActionStartRunningTimeSeconds() == -1); WAS '7', me); END; g_index = -1; CHECK((Dirty(), a)->CCreatureActionBase::GetActionStartRunningTimeSeconds() == -1); WAS '7', me); END; g_index = 1; CHECK((Dirty(), a)->CCreatureActionBase::GetActionStartRunningTimeSeconds() == 6);
    if (g_bad) { printf("006923a0 FAIL\n"); return 1; }
    printf("006923a0_TEST PASS\n");
    return 0;
}

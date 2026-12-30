// Behaviour test of 0x00856A20, run on the object of the row: the frame of the action comes from its event, the length from the animation, both wait for the delay
#define ROW "00856a20"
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
static long g_delay; static void* g_table[80];
static long __fastcall Delay(void* self, int) { Did('6', (long)self); return g_delay; }
static bool g_has; static float g_time;
class CCharString; extern const CCharString PERFORM_ACTION;
class CCombatActionBase;
class CMainGameComponent;
class CBaseIntelligentPointer;
class CBaseObject;
class CThingCreatureBase;
namespace NAnimationEvents { class CManager; }
class CCharString;
class CCombatActionBase { protected: void InitialiseActionTimes();  friend int __cdecl ::main(); };
class CMainGameComponent { protected: static long ConstantFPS;  friend int __cdecl ::main(); };
class CBaseIntelligentPointer { public: CBaseObject * GetPItem() const;  friend int __cdecl ::main(); };
class CThingCreatureBase { public: float GetAnimDuration(long a0) const;  friend int __cdecl ::main(); };
namespace NAnimationEvents { class CManager { public: float GetEventTimeInSeconds(unsigned long a0, CCharString const & a1) const; public: bool AnimHasEvent(unsigned long a0, CCharString const & a1) const;  friend int __cdecl ::main(); }; }
class CCharString {  public: long v; CCharString() : v(0) { } friend int __cdecl ::main(); };
long CMainGameComponent::ConstantFPS;
CBaseObject * CBaseIntelligentPointer::GetPItem() const { return (CBaseObject*)((long*)this)[1]; }
float CThingCreatureBase::GetAnimDuration(long a0) const { Did('q', (long)this, a0); return 2.5f; }
float NAnimationEvents::CManager::GetEventTimeInSeconds(unsigned long a0, CCharString const & a1) const { Did('t', (long)this, a0, (long)&a1); return g_time; }
bool NAnimationEvents::CManager::AnimHasEvent(unsigned long a0, CCharString const & a1) const { Did('h', (long)this, a0, (long)&a1); return g_has; }
CCharString const PERFORM_ACTION;
namespace NAnimationEvents { NAnimationEvents::CManager & __fastcall GetGameEventManager() { Did('m'); return *(NAnimationEvents::CManager*)0x90; } }
int main()
{
    long self[0x40], entry[2] = { 12, 0 }; memset(self, 0, sizeof self); self[0] = (long)g_table; g_table[6] = (void*)Delay; self[3] = 0x77; self[4] = 1000; self[5] = -1; self[0x1d] = (long)entry; g_delay = 7; g_time = 1.5f; CMainGameComponent::ConstantFPS = 30; CCombatActionBase* c = (CCombatActionBase*)self; long s = (long)self, n = (long)&PERFORM_ACTION;
    (Dirty(), c)->InitialiseActionTimes(); WAS 'm'); WAS 'h', 0x90, 12, n); WAS 'q', 0x77, 12); WAS '6', s); END; CHECK(self[4] == 82 && self[5] == -1 && ((char*)self)[0xde] == 0);
    self[5] = 0; (Dirty(), c)->InitialiseActionTimes(); WAS 'm'); WAS 'h', 0x90, 12, n); WAS 'q', 0x77, 12); WAS '6', s); WAS '6', s); END; CHECK(self[4] == 82 && self[5] == 7);
    g_has = true; (Dirty(), c)->InitialiseActionTimes(); WAS 'm'); WAS 'h', 0x90, 12, n); WAS 't', 0x90, 12, n); WAS 'q', 0x77, 12); WAS '6', s); WAS '6', s); END; CHECK(self[4] == 82 && self[5] == 52 && ((char*)self)[0xde] == 1 && ((char*)self)[0xdd] == 0 && ((char*)self)[0xdf] == 0);
    if (g_bad) { printf("00856a20 FAIL\n"); return 1; }
    printf("00856a20_TEST PASS\n");
    return 0;
}

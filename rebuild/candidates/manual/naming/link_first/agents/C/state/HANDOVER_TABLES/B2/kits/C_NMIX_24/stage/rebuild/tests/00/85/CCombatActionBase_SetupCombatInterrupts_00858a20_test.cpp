// Behaviour test of 0x00858A20, run on the object of the row: the times of the combat events of an animation: the end of the strike comes earlier for a quick creature, the combo, the movement and the stretch with a changed speed
#define ROW "00858a20"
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
static void __fastcall DeleteDef(void* self, int) { Did('D', (long)self); }
static void* g_deftable[2] = { 0, (void*)DeleteDef };
static long g_delay;
static long __fastcall Delay(void* self, int) { Did('6', (long)self); return g_delay; }
class CCharString; extern const CCharString STRIKE_ACTION_FINISHED; extern const CCharString STRIKE_EVENT_RESET_COMBO; extern const CCharString COMBAT_ACTION_EVENT_ALLOW_MOVEMENT_INTERRUPT;
static int g_has; static const float* g_times; static void* g_man; static void* g_stats; static bool g_none, g_empty; static long g_info[1] = { 77 };
template <class S> static int Which(const S& name) { if (&name == &STRIKE_ACTION_FINISHED) return 0; if (&name == &STRIKE_EVENT_RESET_COMBO) return 1; if (&name == &COMBAT_ACTION_EVENT_ALLOW_MOVEMENT_INTERRUPT) return 2; return !strcmp(name.Text, "STRIKE_SPEED_VARIATION_START") ? 3 : !strcmp(name.Text, "STRIKE_SPEED_VARIATION_END") ? 4 : 5; }
static void __fastcall Events(void* self, int, unsigned long animation, long* out) { Did('E', (long)self, animation); if (out[0] || out[1] || out[2]) ++g_bad; if (g_empty) return; out[0] = (long)calloc(2, 8); out[1] = out[2] = out[0] + 16; }
static void* __fastcall SubDef(void* self, int, const char* const* name) { Did('b', (long)self, !strcmp(*name, "CCreatureStatsDef")); return g_none ? 0 : g_info; }
class CCombatActionBase;
class CCharString;
class CMainGameComponent;
class CBaseIntelligentPointer;
class CBaseObject;
class CDefinitionManager;
class CDefClassBase;
template <class> class CDefPointer;
namespace NAnimationEvents { class CManager; }
class CCombatActionBase { protected: void SetupCombatInterrupts();  friend int __cdecl ::main(); };
class CCharString { public: CCharString(char const * a0, long a1); public: ~CCharString();  public: const char* Text; CCharString() : Text(0) { } friend int __cdecl ::main(); };
class CMainGameComponent { protected: static long ConstantFPS;  friend int __cdecl ::main(); };
class CBaseIntelligentPointer { public: CBaseObject * GetPItem() const;  friend int __cdecl ::main(); };
class CDefinitionManager { protected: CDefPointer<CDefClassBase> GetPDefFromGlobalIndex(long a0);  friend int __cdecl ::main(); };
template<> class CDefPointer<CDefClassBase> {  public: void* Object; CDefPointer(void* p) : Object(p) { } CDefPointer(const CDefPointer& o) : Object(o.Object) { } friend int __cdecl ::main(); };
namespace NAnimationEvents { class CManager { public: float GetEventTimeInSeconds(unsigned long a0, CCharString const & a1) const; public: bool AnimHasEvent(unsigned long a0, CCharString const & a1) const;  friend int __cdecl ::main(); }; }
CCharString::CCharString(char const * a0, long a1) { Text = a0; if (a1 != -1) ++g_bad; ++g_live; }
long CMainGameComponent::ConstantFPS;
CBaseObject * CBaseIntelligentPointer::GetPItem() const { return (CBaseObject*)((long*)this)[1]; }
CCharString::~CCharString() { --g_live; }
void __cdecl operator delete(void * a0) { }
CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long a0) { Did('x', (long)this, a0); ++((long*)g_stats)[1]; return CDefPointer<CDefClassBase>(g_stats); }
CCharString const COMBAT_ACTION_EVENT_ALLOW_MOVEMENT_INTERRUPT;
CCharString const STRIKE_EVENT_RESET_COMBO;
float NAnimationEvents::CManager::GetEventTimeInSeconds(unsigned long a0, CCharString const & a1) const { int k = Which(a1); Did('t', (long)this, a0, k); return g_times[k]; }
bool NAnimationEvents::CManager::AnimHasEvent(unsigned long a0, CCharString const & a1) const { int k = Which(a1); Did('h', (long)this, a0, k); return (g_has >> k & 1) != 0; }
CCharString const STRIKE_ACTION_FINISHED;
namespace NAnimationEvents { NAnimationEvents::CManager & __fastcall GetGameEventManager() { Did('m'); return *(NAnimationEvents::CManager*)g_man; } }
int main()
{
    static long self[0x40], entry[1] = { 12 }, creature[0x20], base[8], stats[0x10], man[1]; static void* bt[20]; static void* mt[1]; static void* st[8]; bt[14] = (void*)SubDef; mt[0] = (void*)Events; st[6] = (void*)Delay; self[0] = (long)st; self[0x1d] = (long)entry; self[3] = (long)creature; creature[0x1c] = (long)base; base[0] = (long)bt; base[7] = 0x660; man[0] = (long)mt; g_man = man; stats[0] = (long)g_deftable; stats[1] = 1; F(stats, 0x3c) = 0.5f; g_stats = stats; g_delay = 10; CMainGameComponent::ConstantFPS = 20;
    long me = (long)self, m = (long)man; CCombatActionBase* s = (CCombatActionBase*)self; char* flag = (char*)self + 0xd8; static const float times[5] = { 2, 3, 1.5f, 4, 5 }; g_times = times;
    #define SET self[4] = 90; F(self, 0xc4) = 11; F(self, 0xc8) = 12; self[0x33] = 13; F(self, 0xd0) = 14; F(self, 0xd4) = 15; flag[0] = flag[1] = flag[2] = 0; g_live = 2
    #define RUN (Dirty(), s)->SetupCombatInterrupts(); CHECK(g_live == 0); WAS 'm'); WAS 'E', m, 12)
    #define IS(a, b, c, d, e) CHECK((F(self, 0xc4) == a && F(self, 0xc8) == b && self[0x33] == c && F(self, 0xd0) == d && F(self, 0xd4) == e && !self[0x30]))
    SET; g_has = 0; RUN; WAS 'h', m, 12, 0); WAS 'h', m, 12, 1); WAS 'h', m, 12, 2); WAS 'h', m, 12, 3); END; IS(11, 12, 13, 14, 15); CHECK(!flag[0] && !flag[1] && !flag[2]);
    SET; g_has = 31; RUN; WAS 'h', m, 12, 0); WAS 't', m, 12, 0); WAS '6', me); WAS 'b', (long)base, 1); WAS 'x', 0x660, 77); WAS 'h', m, 12, 1); WAS 't', m, 12, 1); WAS 'h', m, 12, 2); WAS 't', m, 12, 2); WAS 'h', m, 12, 3); WAS 't', m, 12, 3); WAS 'h', m, 12, 4); WAS 't', m, 12, 4); WAS '6', me); END; IS(2.5f, 3, 40, 4, 5); CHECK(flag[0] == 1 && flag[1] == 1 && flag[2] == 1 && stats[1] == 1);
    SET; g_has = 8; RUN; WAS 'h', m, 12, 0); WAS 'h', m, 12, 1); WAS 'h', m, 12, 2); WAS 'h', m, 12, 3); WAS 't', m, 12, 3); WAS 'h', m, 12, 4); END; IS(11, 12, 13, -1, -1); SET; g_has = 16; RUN; CHECK(g_did == 6); g_did = g_read = 0; IS(11, 12, 13, 14, 15);
    SET; g_has = 1; g_none = true; RUN; WAS 'h', m, 12, 0); WAS 't', m, 12, 0); WAS '6', me); WAS 'b', (long)base, 1); WAS 'h', m, 12, 1); WAS 'h', m, 12, 2); WAS 'h', m, 12, 3); END; IS(2, 12, 13, 14, 15); CHECK(flag[0] && !flag[1] && !flag[2]); g_none = false; stats[1] = 0; SET; RUN; CHECK(stats[1] == 0 && g_calls[g_did - 4].What == 'D'); g_did = g_read = 0; stats[1] = 1;
    SET; g_has = 2; RUN; CHECK(!flag[0] && flag[1] && !flag[2]); g_did = g_read = 0; IS(11, 3, 13, 14, 15); SET; g_has = 4; RUN; CHECK(!flag[0] && !flag[1] && flag[2]); IS(11, 12, 40, 14, 15); g_did = g_read = 0; g_empty = true; SET; g_live = 0; RUN;
    if (g_bad) { printf("00858a20 FAIL\n"); return 1; }
    printf("00858a20_TEST PASS\n");
    return 0;
}

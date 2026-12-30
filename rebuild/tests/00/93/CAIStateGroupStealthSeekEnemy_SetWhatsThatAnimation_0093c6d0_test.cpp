// Behaviour test of 0x0093C6D0, run on the object of the row: a surprised animation is played to its end; the group ends unless the seek can go on and the enemy still stands where he was seen
#define ROW "0093c6d0"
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
static bool g_run; static long g_result, g_made; extern const float DELTA_NOTIONAL_ZERO;
class CAIStateGroup_StealthSeekEnemy;
class CTCPerceiveThing;
class CCreatureActionBase;
class CAIStateGroupBase;
enum EAIActionReturn { };
class CCreatureAction_PlayAnimation;
class CThingCreatureBase;
class CAnimationEntry;
class CSoundPair;
class CCharString;
class CAIStateGroup_StealthSeekEnemy { private: void SetWhatsThatAnimation(CTCPerceiveThing const * a0); private: bool IsStillRunnable(CTCPerceiveThing const & a0) const;  friend int __cdecl ::main(); };
class CCreatureActionBase { public: virtual ~CCreatureActionBase();  public: long v[41]; CCreatureActionBase() { } friend int __cdecl ::main(); };
class CAIStateGroupBase { public: void Terminate(); protected: EAIActionReturn AIAction_PerformAction(CCreatureActionBase const & a0);  friend int __cdecl ::main(); };
class CCreatureAction_PlayAnimation : public CCreatureActionBase { public: CCreatureAction_PlayAnimation(CThingCreatureBase & a0, CAnimationEntry const & a1, CSoundPair const & a2, bool a3, bool a4, bool a5, long a6, long a7);  friend int __cdecl ::main(); };
class CThingCreatureBase { public: CAnimationEntry const & GetRandomAnimFromName(CCharString const & a0, long a1) const;  friend int __cdecl ::main(); };
class CCharString { public: ~CCharString(); public: CCharString(char const * a0, long a1);  public: const char* Text; friend int __cdecl ::main(); };
CCreatureActionBase::~CCreatureActionBase() { Did('~', (long)this == g_made); }
void CAIStateGroupBase::Terminate() { Did('t', (long)this); }
float const DELTA_NOTIONAL_ZERO = 0.5f;
bool CAIStateGroup_StealthSeekEnemy::IsStillRunnable(CTCPerceiveThing const & a0) const { Did('i', (long)this, (long)&a0); return g_run; }
EAIActionReturn CAIStateGroupBase::AIAction_PerformAction(CCreatureActionBase const & a0) { Did('a', (long)this, (long)&a0 == g_made); long r = g_result; return *(EAIActionReturn*)&r; }
CCreatureAction_PlayAnimation::CCreatureAction_PlayAnimation(CThingCreatureBase & a0, CAnimationEntry const & a1, CSoundPair const & a2, bool a3, bool a4, bool a5, long a6, long a7) { g_made = (long)this; Did('c', (long)&a0, (long)&a1, ((const long*)&a2)[0], ((const long*)&a2)[1]); Did('f', a3 + 2 * a4 + 4 * a5, a6, a7); }
CCharString::~CCharString() { --g_live; }
CAnimationEntry const & CThingCreatureBase::GetRandomAnimFromName(CCharString const & a0, long a1) const { Did('r', (long)this, !strcmp(a0.Text, "WHATS_THAT"), a1); return *(const CAnimationEntry*)0x7700; }
CCharString::CCharString(char const * a0, long a1) { Text = a0; if (a1 != -1) ++g_bad; ++g_live; }
int main()
{
    static long self[0x10], brain[8], perceive[0x10]; self[1] = (long)brain; brain[6] = 0x700; long me = (long)self, p = (long)perceive; for (int i = 0; i < 3; ++i) F(self, 0x1c + 4 * i) = F(perceive, 0x20 + 4 * i) = i + 1.0f; CAIStateGroup_StealthSeekEnemy* s = (CAIStateGroup_StealthSeekEnemy*)self;
    #define RUN (Dirty(), s)->SetWhatsThatAnimation((const CTCPerceiveThing*)perceive); CHECK(g_live == 0); WAS 'r', 0x700, 1, -1); WAS 'c', 0x700, 0x7700, 0, 0); WAS 'f', 2, 0, 0); WAS 'a', me, 1); WAS '~', 1)
    g_result = 2; g_run = true; RUN; WAS 'i', me, p); END; F(perceive, 0x28) = 3.25f; RUN; WAS 'i', me, p); END; for (int i = 0; i < 3; ++i) { F(perceive, 0x20) = 1; F(perceive, 0x24) = 2; F(perceive, 0x28) = 3; F(perceive, 0x20 + 4 * i) += 0.75f; RUN; WAS 'i', me, p); WAS 't', me); END; }
    F(perceive, 0x28) = 3; F(perceive, 0x20) = 0.25f; RUN; WAS 'i', me, p); WAS 't', me); END; F(perceive, 0x20) = 1; g_run = false; RUN; WAS 'i', me, p); WAS 't', me); END; g_run = true; g_result = 1; RUN; WAS 't', me); END; g_result = 3; RUN; WAS 't', me); END;
    if (g_bad) { printf("0093c6d0 FAIL\n"); return 1; }
    printf("0093c6d0_TEST PASS\n");
    return 0;
}

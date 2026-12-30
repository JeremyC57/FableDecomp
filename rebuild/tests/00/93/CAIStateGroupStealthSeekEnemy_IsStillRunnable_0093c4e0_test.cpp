// Behaviour test of 0x0093C4E0, run on the object of the row: a living enemy that is still perceived, may be targeted, is an enemy and worth an attack
#define ROW "0093c4e0"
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
static void Entry(long* thing, int key, long component, bool over) { long* p = (long*)thing[0x11]; int n = (thing[0x12] - thing[0x11]) / 8, i; for (i = 0; i < n; ++i) if (p[2 * i] == key) { if (over) p[2 * i + 1] = component; return; } long* q = (long*)calloc(40, 8); if (!n) { q[0] = -5; q[1] = 0x660; n = 1; } else memcpy(q, p, n * 8); for (i = n; q[2 * i - 2] > key; --i) { q[2 * i] = q[2 * i - 2]; q[2 * i + 1] = q[2 * i - 1]; } q[2 * i] = key; q[2 * i + 1] = component; thing[0x11] = (long)q; thing[0x12] = (long)(q + 2 * n + 2); }
// the bit of the component and its entry in the sorted list, with a strange entry just below and just above it
static void Components(long* thing, int key, void* component) { Entry(thing, key - 1, 0x661, false); Entry(thing, key + 1, 0x662, false); Entry(thing, key, (long)component, true); thing[8 + key / 32] |= 1L << key % 32; }
static bool g_stopping, g_willing, g_enemies, g_valid; static void* g_seen;
class CAIStateGroup_StealthSeekEnemy;
class CTCPerceiveThing;
class CBaseIntelligentPointer;
class CBaseObject;
class CThingAICreature;
class CThing;
class CTCEnemy;
class CTCTargetingAI;
class CAIStateGroupBase;
class CAIStateGroup_StealthSeekEnemy { private: bool IsStillRunnable(CTCPerceiveThing const & a0) const;  friend int __cdecl ::main(); };
class CTCPerceiveThing { public: CThing const * GetPerceivedThing() const;  friend int __cdecl ::main(); };
class CBaseIntelligentPointer { public: CBaseObject * GetPItem() const;  friend int __cdecl ::main(); };
class CTCEnemy { public: static bool __fastcall AreThingsEnemies(CThing const & a0, CThing const & a1);  friend int __cdecl ::main(); };
class CTCTargetingAI { public: bool IsThingValidTarget(CThing const & a0) const;  friend int __cdecl ::main(); };
class CAIStateGroupBase { protected: bool IsStopping() const;  friend int __cdecl ::main(); };
CBaseObject * CBaseIntelligentPointer::GetPItem() const { return (CBaseObject*)((long*)this)[1]; }
namespace NCreatureAI { bool __fastcall IsWillingToAttackTarget(CThingAICreature const * a0, CThing const * a1) { Did('w', (long)a0, (long)a1); return g_willing; } }
bool __fastcall CTCEnemy::AreThingsEnemies(CThing const & a0, CThing const & a1) { Did('e', (long)&a0, (long)&a1); return g_enemies; }
bool CTCTargetingAI::IsThingValidTarget(CThing const & a0) const { Did('v', (long)this, (long)&a0); return g_valid; }
CThing const * CTCPerceiveThing::GetPerceivedThing() const { Did('P', (long)this); return (const CThing*)g_seen; }
bool CAIStateGroupBase::IsStopping() const { Did('i', (long)this); return g_stopping; }
int main()
{
    static long self[8], brain[8], creature[0x60], enemy[0x60], other[0x60], target[2], perceive[0x10]; self[1] = (long)brain; brain[6] = (long)creature; self[6] = (long)enemy; long c = (long)creature, e = (long)enemy, p = (long)perceive, t = (long)target, me = (long)self; const CTCPerceiveThing& pt = *(const CTCPerceiveThing*)perceive;
    const CAIStateGroup_StealthSeekEnemy* s = (const CAIStateGroup_StealthSeekEnemy*)self; Components(creature, 8, target); g_seen = enemy; g_valid = g_enemies = g_willing = true; CHECK(!(Dirty(), s)->IsStillRunnable(pt)); WAS 'i', me); END;
    ((char*)perceive)[0x2e] = 1; CHECK((Dirty(), s)->IsStillRunnable(pt)); WAS 'i', me); WAS 'P', p); WAS 'v', t, e); WAS 'e', e, c); WAS 'w', c, e); END; ((char*)perceive)[0x2e] = 0; F(perceive, 0x18) = 0.5f; CHECK((Dirty(), s)->IsStillRunnable(pt)); g_did = 0; F(perceive, 0x18) = -0.5f; CHECK((Dirty(), s)->IsStillRunnable(pt)); g_did = 0;
    g_willing = false; CHECK(!(Dirty(), s)->IsStillRunnable(pt)); WAS 'i', me); WAS 'P', p); WAS 'v', t, e); WAS 'e', e, c); WAS 'w', c, e); END; g_enemies = false; CHECK(!(Dirty(), s)->IsStillRunnable(pt)); WAS 'i', me); WAS 'P', p); WAS 'v', t, e); WAS 'e', e, c); END; g_valid = false; CHECK(!(Dirty(), s)->IsStillRunnable(pt)); WAS 'i', me); WAS 'P', p); WAS 'v', t, e); END;
    creature[8] = 0; CHECK(!(Dirty(), s)->IsStillRunnable(pt)); WAS 'i', me); WAS 'P', p); END; creature[8] = 0x100; g_seen = other; CHECK(!(Dirty(), s)->IsStillRunnable(pt)); WAS 'i', me); WAS 'P', p); END; g_stopping = true; CHECK(!(Dirty(), s)->IsStillRunnable(pt)); WAS 'i', me); END; g_stopping = false;
    ((char*)enemy)[0x91] = 1; CHECK(!(Dirty(), s)->IsStillRunnable(pt)); END; self[6] = 0; CHECK(!(Dirty(), s)->IsStillRunnable(pt)); END;
    if (g_bad) { printf("0093c4e0 FAIL\n"); return 1; }
    printf("0093c4e0_TEST PASS\n");
    return 0;
}

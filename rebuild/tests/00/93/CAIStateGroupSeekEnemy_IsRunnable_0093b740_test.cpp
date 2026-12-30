// Behaviour test of 0x0093B740, run on the object of the row: an enemy that is seen and was seen less than fifteen seconds ago, or that the creature knows of; the enemy is kept
#define ROW "0093b740"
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
static bool g_aware, g_willing, g_known; static void* g_seen; static void* g_best; static void* __fastcall Best(void* self, int) { Did('B', (long)self); return g_best; }
class CAIStateGroup_SeekEnemy;
class CMainGameComponent;
class CBaseIntelligentPointer;
class CBaseObject;
class CThingAICreature;
class CThing;
template <class> class CIntelligentPointer;
class CTCPerceiveThing;
class CAIStateGroup_SeekEnemy { public: virtual bool IsRunnable();  friend int __cdecl ::main(); };
class CMainGameComponent { protected: static long ConstantFPS;  friend int __cdecl ::main(); };
class CBaseIntelligentPointer { public: virtual ~CBaseIntelligentPointer(); public: void SetPItem(CBaseObject * a0); public: CBaseObject * GetPItem() const;  friend int __cdecl ::main(); };
template<> class CIntelligentPointer<CThing> { public: CIntelligentPointer(CThing * a0);  friend int __cdecl ::main(); };
class CTCPerceiveThing { public: bool IsAwareOfThing() const; public: CThing const * GetPerceivedThing() const;  friend int __cdecl ::main(); };
long CMainGameComponent::ConstantFPS;
CBaseIntelligentPointer::~CBaseIntelligentPointer() { }
void CBaseIntelligentPointer::SetPItem(CBaseObject * a0) { Did('s', (long)this, (long)a0); ((long*)this)[1] = (long)a0; }
CBaseObject * CBaseIntelligentPointer::GetPItem() const { return (CBaseObject*)((long*)this)[1]; }
namespace NCreatureAI { bool __fastcall IsAwareOfThing(CThingAICreature const * a0, CThing const * a1, bool a2) { Did('A', (long)a0, (long)a1, a2); return g_aware; } }
CIntelligentPointer<CThing>::CIntelligentPointer(CThing * a0) { Did('c', (long)a0); ((long*)this)[1] = (long)a0; }
bool CTCPerceiveThing::IsAwareOfThing() const { Did('a', (long)this); return g_known; }
CThing const * CTCPerceiveThing::GetPerceivedThing() const { Did('P', (long)this); return (const CThing*)g_seen; }
namespace NCreatureAI { bool __fastcall IsWillingToAttackTarget(CThingAICreature const * a0, CThing const * a1) { Did('w', (long)a0, (long)a1); return g_willing; } }
int main()
{
    static long self[8], brain[8], creature[0x60], enemy[0x60], targeting[2], perceive[0x10]; static void* table[40]; table[29] = (void*)Best; self[1] = (long)brain; brain[6] = (long)creature; targeting[0] = (long)table; CMainGameComponent::ConstantFPS = 30; long c = (long)creature, e = (long)enemy, p = (long)perceive, ptr = (long)(self + 5), t = (long)targeting;
    CAIStateGroup_SeekEnemy* s = (CAIStateGroup_SeekEnemy*)self; CHECK(!(Dirty(), s)->CAIStateGroup_SeekEnemy::IsRunnable()); END; Components(creature, 8, targeting); creature[9] = ~0x100000L; g_best = 0; CHECK(!(Dirty(), s)->CAIStateGroup_SeekEnemy::IsRunnable()); WAS 'B', t); END;
    g_best = enemy; ((char*)enemy)[0x91] = 1; CHECK(!(Dirty(), s)->CAIStateGroup_SeekEnemy::IsRunnable()); WAS 'B', t); END; ((char*)enemy)[0x91] = 0; CHECK(!(Dirty(), s)->CAIStateGroup_SeekEnemy::IsRunnable()); WAS 'B', t); WAS 'w', c, e); END;
    g_willing = true; CHECK(!(Dirty(), s)->CAIStateGroup_SeekEnemy::IsRunnable()); WAS 'B', t); WAS 'w', c, e); WAS 'A', c, e, 1); END; g_aware = true; CHECK((Dirty(), s)->CAIStateGroup_SeekEnemy::IsRunnable()); WAS 'B', t); WAS 'w', c, e); WAS 'A', c, e, 1); WAS 'c', e); WAS 's', ptr, e); END; CHECK(self[6] == e);
    creature[9] = 0; Components(creature, 0x34, perceive); self[6] = 0; g_seen = (void*)0x99; CHECK((Dirty(), s)->CAIStateGroup_SeekEnemy::IsRunnable()); WAS 'B', t); WAS 'w', c, e); WAS 'P', p); WAS 'A', c, e, 1); WAS 'c', e); WAS 's', ptr, e); END; CHECK(self[6] == e);
    g_seen = enemy; self[6] = 0; perceive[7] = 449; CHECK(!(Dirty(), s)->CAIStateGroup_SeekEnemy::IsRunnable()); WAS 'B', t); WAS 'w', c, e); WAS 'P', p); WAS 'a', p); END; g_known = true; CHECK((Dirty(), s)->CAIStateGroup_SeekEnemy::IsRunnable()); WAS 'B', t); WAS 'w', c, e); WAS 'P', p); WAS 'a', p); WAS 'c', e); WAS 's', ptr, e); END; CHECK(self[6] == e);
    perceive[7] = 451; CHECK(!(Dirty(), s)->CAIStateGroup_SeekEnemy::IsRunnable()); g_did = 0; perceive[7] = 450; CHECK(!(Dirty(), s)->CAIStateGroup_SeekEnemy::IsRunnable()); WAS 'B', t); WAS 'w', c, e); WAS 'P', p); WAS 'a', p); END; perceive[7] = -1; CHECK(!(Dirty(), s)->CAIStateGroup_SeekEnemy::IsRunnable()); g_did = 0; perceive[7] = 0; CHECK((Dirty(), s)->CAIStateGroup_SeekEnemy::IsRunnable());
    if (g_bad) { printf("0093b740 FAIL\n"); return 1; }
    printf("0093b740_TEST PASS\n");
    return 0;
}

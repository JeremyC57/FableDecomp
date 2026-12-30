// Behaviour test of 0x008D5970, run on the object of the row: a living creature makes its noise; when there is a shot, it flies from the weapon in its hand to the target, as true as the creature aims
#define ROW "008d5970"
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
static void __fastcall DeleteDef(void* self, int) { Did('D', (long)self); }
static void* g_deftable[2] = { 0, (void*)DeleteDef };
static void* g_out;
class CCreatureAction_FireMissileTest;
class CBaseIntelligentPointer;
class CBaseObject;
class CThing;
class CMeleeCombatAbilityDef;
template <class> class CDefPointer;
class C3DVector;
class CRightHandedSet;
class CTCCarrying;
class CThingCreatureBase;
class CCharString;
class CCreatureAction_FireMissileTest { public: virtual void PerformAction();  friend int __cdecl ::main(); };
class CBaseIntelligentPointer { public: CBaseObject * GetPItem() const;  friend int __cdecl ::main(); };
class CTCCarrying { public: CThing * GetThingInPrimarySlot() const;  friend int __cdecl ::main(); };
class CThingCreatureBase { public: long GetShotAccuracyPercentage() const; public: void MakeNoise(CCharString const & a0);  friend int __cdecl ::main(); };
class CCharString { public: ~CCharString(); public: CCharString(char const * a0, long a1);  public: const char* Text; CCharString() : Text(0) { } friend int __cdecl ::main(); };
CBaseObject * CBaseIntelligentPointer::GetPItem() const { return (CBaseObject*)((long*)this)[1]; }
namespace NThingShot { CThing * __fastcall CreateShot(long a0, CThing * a1, CThing * a2, CThing const * a3, float a4, float a5, float a6, CDefPointer<CMeleeCombatAbilityDef const> const & a7, C3DVector const * a8, CRightHandedSet const * a9) { Did('S', a0, (long)a1, (long)a2, (long)a3); Did('s', (long)a4, (long)a5, (long)a6); if (a5 != 1 || a6 != 1) ++g_bad; Did('z', *(long*)&a7, (long)a8 | (long)a9); *(void**)&a7 = g_out; return 0; } }
CThing * CTCCarrying::GetThingInPrimarySlot() const { Did('P', (long)this); return (CThing*)0x701; }
long CThingCreatureBase::GetShotAccuracyPercentage() const { Did('A', (long)this); return 75; }
CCharString::~CCharString() { --g_live; }
void CThingCreatureBase::MakeNoise(CCharString const & a0) { Did('N', (long)this, !strcmp(a0.Text, "SIMPLE_NOISE")); }
CCharString::CCharString(char const * a0, long a1) { Text = a0; if (a1 != -1) ++g_bad; ++g_live; }
int main()
{
    static long self[0x30], shooter[0x60], target[2], def[2]; long c = (long)shooter; self[3] = c; self[0x2b] = (long)target; def[0] = (long)g_deftable; def[1] = 2; CCreatureAction_FireMissileTest* s = (CCreatureAction_FireMissileTest*)self;
    #define RUN (Dirty(), s)->CCreatureAction_FireMissileTest::PerformAction(); CHECK(g_live == 0)
    #define SHOT(w) WAS 'S', 33, c, w, (long)target); WAS 's', 75, 1, 1); WAS 'z', 0, 0)
    RUN; WAS 'N', c, 1); END; self[0x2c] = 33; RUN; WAS 'N', c, 1); WAS 'A', c); SHOT(0); END; Components(shooter, 0x46, (void*)0x700); RUN; WAS 'N', c, 1); WAS 'A', c); WAS 'P', 0x700); SHOT(0x701); END;
    g_out = def; RUN; CHECK(def[1] == 1); g_did = 0; RUN; CHECK(def[1] == 0 && g_calls[g_did - 1].What == 'D' && g_calls[g_did - 1].A[0] == (long)def); g_did = 0; ((char*)shooter)[0x91] = 1; RUN; END; self[3] = 0; RUN; END;
    if (g_bad) { printf("008d5970 FAIL\n"); return 1; }
    printf("008d5970_TEST PASS\n");
    return 0;
}

// Behaviour test of 0x0049FFD0, run on the object of the row: the nearest living entrance or teleporter within 30 units of the hero gives the place, its facing and whether it is a teleporter
#define ROW "0049ffd0"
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
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();
static void* g_hero; static long g_list;
static float __fastcall Facing(void* self, int) { Did('v', (long)self); return (float)(((long*)self)[1] + 1); }
class CWorld;
class CThing;
class C3DVector;
class CThingFilter_HasTC;
class CThingFilter_In2DRange;
class CThingSearchTools;
class CClass;
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class list; }
class CTCHeroStats;
class CPlayer;
class CThingPlayerCreature;
class CPlayerManager;
class CWorld { public: void SetKickPos();  friend int __cdecl ::main(); };
class CThing { public: C3DVector const & GetPos() const;  friend int __cdecl ::main(); };
class CThingFilter_HasTC { public: bool operator()(CThing const & a0) const;  friend int __cdecl ::main(); };
class CThingFilter_In2DRange { public: bool operator()(CThing const & a0) const;  friend int __cdecl ::main(); };
class CThingSearchTools { protected: std::list<CClass *, std::allocator<CClass *> > const & PeekClassList() const;  friend int __cdecl ::main(); };
class CTCHeroStats { public: void SetHeroKickPositionForCurrentRegion(C3DVector const & a0, float a1, bool a2);  friend int __cdecl ::main(); };
class CPlayer { public: CThingPlayerCreature * GetPControlledCreature() const;  friend int __cdecl ::main(); };
class CPlayerManager { public: CPlayer & GetMainPlayer();  friend int __cdecl ::main(); };
C3DVector const & CThing::GetPos() const { return *(const C3DVector*)((const char*)this + 0x10); }
bool CThingFilter_HasTC::operator()(CThing const & a0) const { long kind = *(const long*)this; return (((const long*)&a0)[8 + (kind >> 5)] >> (kind & 31) & 1) != 0; }
bool CThingFilter_In2DRange::operator()(CThing const & a0) const { const float* f = (const float*)this; const float* q = (const float*)&a0 + 4; CHECK(f[2] == 70.0f); float d = f[0] - q[0], e = f[1] - q[1]; return d * d + e * e < f[3] * f[3]; }
std::list<CClass *, std::allocator<CClass *> > const & CThingSearchTools::PeekClassList() const { Did('l', (long)this); return *(std::list<CClass*>*)&g_list; }
void CTCHeroStats::SetHeroKickPositionForCurrentRegion(C3DVector const & a0, float a1, bool a2) { Did('s', (long)this, (long)&a0, *(long*)&a1, a2); }
CThingPlayerCreature * CPlayer::GetPControlledCreature() const { Did('h', (long)this); return (CThingPlayerCreature*)g_hero; }
CPlayer & CPlayerManager::GetMainPlayer() { Did('m', (long)this); return *(CPlayer*)0x53; }
int main()
{
    static long world[0x24 / 4], thing[5][0xa0 / 4], node[5][3], list[3], physics[5][2]; static void* table[64]; table[63] = (void*)Facing; long* hero = thing[4]; long entry[2][2] = { { 4, 0x99 }, { 7, 0x98 } }; int i; world[3] = 0x51; world[8] = 0x52; g_hero = hero;
    for (i = 0; i < 5; ++i) { physics[i][0] = (long)table; physics[i][1] = i; thing[i][0x60 / 4] = (long)physics[i]; ((char*)thing[i])[0x91] = 0x0c; node[i][0] = i < 4 ? (long)node[i + 1] : (long)list; node[i][2] = (long)thing[i]; } list[0] = (long)node[0]; g_list = (long)list; hero[0x44 / 4] = (long)entry; hero[0x48 / 4] = (long)(entry + 2);
    for (i = 0; i < 5; ++i) { F(thing[i], 0x14) = 50.0f; F(thing[i], 0x18) = 70.0f; } F(thing[1], 0x18) = 80.0f; F(hero, 0x10) = 100.0f; static const float x[4] = { 112.0f, 105.0f, 101.0f, 131.0f }; for (i = 0; i < 4; ++i) F(thing[i], 0x10) = x[i]; thing[0][0x2c / 4] = 1 << 3; thing[1][0x38 / 4] = 1 << 29; thing[3][0x2c / 4] = 1 << 3;    // 0 entrance, 1 teleporter, 2 neither, 3 entrance too far away
    CWorld* p = (CWorld*)world; float f; p->SetKickPos(); WAS 'm', 0x51); WAS 'h', 0x53); END; hero[0x20 / 4] = 0x10;                                                                                                       // a hero without the statistics
    p->SetKickPos(); f = 2.0f; WAS 'm', 0x51); WAS 'h', 0x53); WAS 'l', 0x52); WAS 'v', (long)physics[1]); WAS 's', 0x99, (long)&F(thing[1], 0x10), *(long*)&f, 1); END;
    ((char*)thing[1])[0x91] = 0x0d; p->SetKickPos(); f = 1.0f; WAS 'm', 0x51); WAS 'h', 0x53); WAS 'l', 0x52); WAS 'v', (long)physics[0]); WAS 's', 0x99, (long)&F(thing[0], 0x10), *(long*)&f, 0); END;
    ((char*)thing[0])[0x91] = 0x2c; p->SetKickPos(); WAS 'm', 0x51); WAS 'h', 0x53); WAS 'l', 0x52); END; F(thing[3], 0x10) = 129.0f; p->SetKickPos(); f = 4.0f; WAS 'm', 0x51); WAS 'h', 0x53); WAS 'l', 0x52); WAS 'v', (long)physics[3]); WAS 's', 0x99, (long)&F(thing[3], 0x10), *(long*)&f, 0); END;
    entry[0][0] = 5; hero[0x48 / 4] = (long)(entry + 1); p->SetKickPos(); g_read = 4; WAS 's', 0x98, (long)&F(thing[3], 0x10), *(long*)&f, 0); END;   // not in the map: the entry at the end
    if (g_bad) { printf("0049ffd0 FAIL\n"); return 1; }
    printf("0049ffd0_TEST PASS\n");
    return 0;
}

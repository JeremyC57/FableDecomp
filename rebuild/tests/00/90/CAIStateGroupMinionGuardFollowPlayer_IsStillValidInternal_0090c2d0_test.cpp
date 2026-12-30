// Behaviour test of 0x0090C2D0, run on the object of the row: the hero is in a building of the village of the follower, in a shop open to all or in a house where people live, long enough after the last time, and not in a house of his own
#define ROW "0090c2d0"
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
static long g_frame; static void* g_village; static void* g_hero;
class CAIStateGroup_MinionGuardFollowPlayer;
class CMainGameComponent;
class CBaseIntelligentPointer;
class CBaseObject;
class CWorld;
class CAIStateGroupBase;
class CThingBuilding;
class CSimBuildingDef;
template <class> class CDefPointer;
class CTCVillageMember;
class CTCVillage;
class CPlayer;
class CThingPlayerCreature;
class CAIStateGroup_MinionGuardFollowPlayer { protected: virtual bool IsStillValidInternal(bool a0) const;  friend int __cdecl ::main(); };
class CMainGameComponent { protected: static CMainGameComponent * PMainGameComponent;  friend int __cdecl ::main(); };
class CBaseIntelligentPointer { public: CBaseObject * GetPItem() const;  friend int __cdecl ::main(); };
class CWorld { public: static long __fastcall GetFrame(); public: CPlayer const * PeekMyPlayer() const;  friend int __cdecl ::main(); };
class CAIStateGroupBase { protected: CWorld & GetWorld() const;  friend int __cdecl ::main(); };
class CThingBuilding { public: CDefPointer<CSimBuildingDef const> PeekPSimDefinition() const;  friend int __cdecl ::main(); };
template<> class CDefPointer<CSimBuildingDef const> {  public: const CSimBuildingDef* Object; CDefPointer(void* p) : Object((const CSimBuildingDef*)p) { } CDefPointer(const CDefPointer& other) : Object(other.Object) { } friend int __cdecl ::main(); };
class CTCVillageMember { public: CTCVillage * GetPVillage() const;  friend int __cdecl ::main(); };
class CPlayer { public: CThingPlayerCreature * GetPControlledCreature() const;  friend int __cdecl ::main(); };
CMainGameComponent * CMainGameComponent::PMainGameComponent;
CBaseObject * CBaseIntelligentPointer::GetPItem() const { return (CBaseObject*)((long*)this)[1]; }
long __fastcall CWorld::GetFrame() { Did('f'); return g_frame; }
CWorld & CAIStateGroupBase::GetWorld() const { Did('W', (long)this); return *(CWorld*)0x600; }
CDefPointer<CSimBuildingDef const> CThingBuilding::PeekPSimDefinition() const { long* def = (long*)((long*)this)[1]; Did('p', (long)this); if (def) ++def[1]; return CDefPointer<const CSimBuildingDef>(def); }
CTCVillage * CTCVillageMember::GetPVillage() const { Did('V', (long)this); return (CTCVillage*)g_village; }
CThingPlayerCreature * CPlayer::GetPControlledCreature() const { Did('C', (long)this); return (CThingPlayerCreature*)g_hero; }
CPlayer const * CWorld::PeekMyPlayer() const { Did('P', (long)this); return (const CPlayer*)0xa00; }
int main()
{
    static long self[8], brain[8], follower[0x60], hero[0x60], tracker[8], house[0x60], village[0x40], open[8], owned[8], def[0x12], game[0x10]; long me = (long)self, h = (long)house, mb = 0x230;
    CMainGameComponent::PMainGameComponent = (CMainGameComponent*)game; game[9] = 0x900; self[1] = (long)brain; brain[6] = (long)follower; g_hero = hero; tracker[4] = h; ((char*)house)[0x10] = 3; house[1] = (long)def; def[0] = (long)g_deftable; def[1] = 2; def[0x11] = 4; g_village = village; village[0x32] = 500; g_frame = 500;
    const CAIStateGroup_MinionGuardFollowPlayer* s = (const CAIStateGroup_MinionGuardFollowPlayer*)self;
    #define RUN (Dirty(), s)->CAIStateGroup_MinionGuardFollowPlayer::IsStillValidInternal(false)
    #define HERO WAS 'P', 0x900); WAS 'C', 0xa00)
    hero[11] = ~0x200000L; CHECK(!RUN); HERO; END; hero[11] = 0; Components(hero, 0x75, tracker); CHECK(!RUN); HERO; END; Components(follower, 0x23, (void*)mb); CHECK(RUN); HERO; WAS 'V', mb); WAS 'V', mb); WAS 'p', h); WAS 'p', h); WAS 'W', me); WAS 'f'); END; CHECK(def[1] == 2);
    g_frame = 499; CHECK(!RUN); g_did = 0; g_frame = 501; Components(house, 0xd5, owned); CHECK(RUN); g_did = 0; ((char*)owned)[0x11] = 1; CHECK(!RUN); g_did = 0; ((char*)owned)[0x11] = 0; def[0x11] = 0; CHECK(!RUN); HERO; WAS 'V', mb); WAS 'V', mb); WAS 'p', h); WAS 'p', h); END; CHECK(def[1] == 2); def[0x11] = 1; def[1] = 0; CHECK(RUN); CHECK(def[1] == 0 && g_calls[6].What == 'D' && g_did == 9); g_did = 0; def[1] = 2;
    house[1] = 0; CHECK(!RUN); HERO; WAS 'V', mb); WAS 'V', mb); WAS 'p', h); END; house[1] = (long)def; house[10] = 0x80000; CHECK(!RUN); HERO; WAS 'V', mb); WAS 'V', mb); END;
    Components(house, 0xbd, open); CHECK(!RUN); HERO; WAS 'V', mb); WAS 'V', mb); END; ((char*)open)[0xc] = 1; CHECK(RUN); HERO; WAS 'V', mb); WAS 'V', mb); WAS 'W', me); WAS 'f'); END; ((char*)owned)[0x11] = 1; CHECK(RUN); g_did = 0; g_frame = 499; CHECK(!RUN); g_did = 0; g_frame = 501; house[10] = ~0x80000L; CHECK(!RUN); HERO; WAS 'V', mb); WAS 'V', mb); END;
    house[10] = 0x80000; g_village = 0; CHECK(!RUN); HERO; WAS 'V', mb); END; g_village = village; ((char*)house)[0x10] = 2; CHECK(!RUN); HERO; END; ((char*)house)[0x10] = 3; ((char*)house)[0x91] = 1; CHECK(!RUN); HERO; END; ((char*)house)[0x91] = 0; tracker[4] = 0; CHECK(!RUN); HERO; END; tracker[4] = h; ((char*)hero)[0x91] = 1; CHECK(!RUN); HERO; END; g_hero = 0; CHECK(!RUN); HERO; END;
    if (g_bad) { printf("0090c2d0 FAIL\n"); return 1; }
    printf("0090c2d0_TEST PASS\n");
    return 0;
}

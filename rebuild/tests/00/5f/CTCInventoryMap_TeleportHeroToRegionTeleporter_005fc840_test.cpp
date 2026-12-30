// Behaviour test of 0x005FC840, run on the object of the row: a living hero and a living teleporter in the region: he goes to it; else nothing
#define ROW "005fc840"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int g_bad, g_live;
// The stack below the caller is filled before each call, so that a start value that gets lost is seen.
static unsigned char g_fill = 0x5a;
static void FillStack() { unsigned char stack[0x800]; memset(stack, g_fill, sizeof stack); }
static void (*Fill)() = FillStack;
#define CHECK(c) do { Fill(); if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
// The calls are written down with Did and read back in their order with WAS; END says that none is left.
struct SCall { char What; long A[4]; }; static SCall g_calls[256]; static int g_did, g_read;
static void Did(char what, long a = 0, long b = 0, long c = 0, long d = 0) { SCall x; x.What = what; x.A[0] = a; x.A[1] = b; x.A[2] = c; x.A[3] = d; if (g_did < 256) g_calls[g_did++] = x; }
static void Was(int line, char what, long a = 0, long b = 0, long c = 0, long d = 0)
{
    SCall x = { 0 }; if (g_read < g_did) x = g_calls[g_read]; ++g_read;
    if (x.What != what || x.A[0] != a || x.A[1] != b || x.A[2] != c || x.A[3] != d) { ++g_bad; printf("%s line %d: call %c %lx %lx %lx %lx, not %c %lx %lx %lx %lx\n", ROW, line, x.What ? x.What : '-', x.A[0], x.A[1], x.A[2], x.A[3], what, a, b, c, d); }
}
#define FILL Fill()
#define END do { CHECK(g_read == g_did); g_read = g_did = 0; } while (0)
#define WAS Was(__LINE__,
static long& W(void* p, unsigned offset) { return *(long*)((char*)p + offset); }
static float& F(void* p, unsigned offset) { return *(float*)((char*)p + offset); }
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();
// slot 1 of a counted object: called when the last reference goes
static void __fastcall Gone(void* self, int) { Did('r', (long)self); }
static void* g_counted[2] = { 0, (void*)Gone };
static long* g_hero; static long* g_thing;
class CTCInventoryMap;
class CThing;
class CRegion;
class CWorldMap;
class CTCBase;
class CPlayer;
class CThingPlayerCreature;
class CPlayerManager;
class CTCBase { protected: CWorldMap const & PeekWorldMap() const; protected: CPlayerManager const & PeekPlayerManager() const;  friend int __cdecl ::main(); };
class CTCInventoryMap : public CTCBase { public: void TeleportHeroToRegionTeleporter(long a0) const; public: void TeleportHeroToTeleporter(CThing & a0) const; private: CThing * GetRegionTeleporter(CRegion const & a0) const;  friend int __cdecl ::main(); };
class CWorldMap { public: CRegion const & GetRegion(long a0) const;  friend int __cdecl ::main(); };
class CPlayer { public: CThingPlayerCreature const * PeekPControlledCreature() const;  friend int __cdecl ::main(); };
class CPlayerManager { public: CPlayer const & GetMainPlayer() const;  friend int __cdecl ::main(); };
void CTCInventoryMap::TeleportHeroToTeleporter(CThing & a0) const { Did('T', (long)this, (long)&a0); }
CThing * CTCInventoryMap::GetRegionTeleporter(CRegion const & a0) const { Did('t', (long)this, (long)&a0); return (CThing*)g_thing; }
CRegion const & CWorldMap::GetRegion(long a0) const { Did('r', (long)this, a0); return *(CRegion*)0x74; }
CWorldMap const & CTCBase::PeekWorldMap() const { Did('w', (long)this); return *(CWorldMap*)0x73; }
CThingPlayerCreature const * CPlayer::PeekPControlledCreature() const { Did('c', (long)this); return (const CThingPlayerCreature*)g_hero; }
CPlayer const & CPlayerManager::GetMainPlayer() const { Did('m', (long)this); return *(CPlayer*)0x72; }
CPlayerManager const & CTCBase::PeekPlayerManager() const { Did('p', (long)this); return *(CPlayerManager*)0x71; }
int main()
{
    g_read = g_did = 0;
    static long hero[0x80], thing[0x80]; const CTCInventoryMap* map = (const CTCInventoryMap*)0x1000; memset(hero, 0xff, sizeof hero); memset(thing, 0xff, sizeof thing); ((char*)hero)[0x91] = ((char*)thing)[0x91] = (char)0xfe;
    g_hero = hero; g_thing = thing; FILL; map->TeleportHeroToRegionTeleporter(7); WAS 'p', 0x1000); WAS 'm', 0x71); WAS 'c', 0x72);  WAS 'w', 0x1000); WAS 'r', 0x73, 7); WAS 't', 0x1000, 0x74); WAS 'T', 0x1000, (long)thing); END;
    ((char*)thing)[0x91] = 1; FILL; map->TeleportHeroToRegionTeleporter(8); WAS 'p', 0x1000); WAS 'm', 0x71); WAS 'c', 0x72);  WAS 'w', 0x1000); WAS 'r', 0x73, 8); WAS 't', 0x1000, 0x74); END; g_thing = 0; FILL; map->TeleportHeroToRegionTeleporter(8); WAS 'p', 0x1000); WAS 'm', 0x71); WAS 'c', 0x72);  WAS 'w', 0x1000); WAS 'r', 0x73, 8); WAS 't', 0x1000, 0x74); END;
    ((char*)hero)[0x91] = 1; FILL; map->TeleportHeroToRegionTeleporter(8); WAS 'p', 0x1000); WAS 'm', 0x71); WAS 'c', 0x72);  END; g_hero = 0; FILL; map->TeleportHeroToRegionTeleporter(8); WAS 'p', 0x1000); WAS 'm', 0x71); WAS 'c', 0x72);  END;
    if (g_bad) { printf("005fc840 FAIL\n"); return 1; }
    printf("005fc840_TEST PASS\n");
    return 0;
}

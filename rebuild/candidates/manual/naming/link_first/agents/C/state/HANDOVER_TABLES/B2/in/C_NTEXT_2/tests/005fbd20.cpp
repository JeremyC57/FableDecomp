// Behaviour test of 0x005FBD20, run on the object of the row: a living hero and a thing with the component (type 0xdd): the component is told; no hero, a dead hero or no component: nothing
#define ROW "005fbd20"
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
static long* g_hero;
static long g_pairs[4][2];
static void Thing(long* thing, long type, long component)
{
    memset(thing, 0, 0x200); long p[4][2] = { { type - 1, 0x11 }, { type, component }, { type + 1, 0x12 }, { 0, 0x13 } }; memcpy(g_pairs, p, sizeof p); thing[0x11] = (long)g_pairs; thing[0x12] = (long)(g_pairs + 3); thing[0x13] = (long)(g_pairs + 4); thing[8 + type / 32] = 1l << type % 32;
}
class CTCInventoryMap;
class CThing;
class CTCTeleporter;
class CPlayer;
class CThingPlayerCreature;
class CPlayerManager;
class CTCBase;
class CTCBase { protected: CPlayerManager const & PeekPlayerManager() const;  friend int __cdecl ::main(); };
class CTCInventoryMap : public CTCBase { public: void TeleportHeroToTeleporter(CThing & a0) const;  friend int __cdecl ::main(); };
class CTCTeleporter { public: void TeleportHero();  friend int __cdecl ::main(); };
class CPlayer { public: CThingPlayerCreature const * PeekPControlledCreature() const;  friend int __cdecl ::main(); };
class CPlayerManager { public: CPlayer const & GetMainPlayer() const;  friend int __cdecl ::main(); };
void CTCTeleporter::TeleportHero() { Did('T', (long)this); }
CThingPlayerCreature const * CPlayer::PeekPControlledCreature() const { Did('c', (long)this); return (const CThingPlayerCreature*)g_hero; }
CPlayer const & CPlayerManager::GetMainPlayer() const { Did('m', (long)this); return *(CPlayer*)0x72; }
CPlayerManager const & CTCBase::PeekPlayerManager() const { Did('p', (long)this); return *(CPlayerManager*)0x71; }
int main()
{
    g_read = g_did = 0;
    static long hero[0x80], thing[0x80]; const CTCInventoryMap* map = (const CTCInventoryMap*)0x1000; Thing(thing, 0xdd, 0x99); memset(hero, 0xff, sizeof hero); ((char*)hero)[0x91] = (char)0xfe;
    g_hero = hero; FILL; map->TeleportHeroToTeleporter(*(CThing*)thing); WAS 'p', 0x1000); WAS 'm', 0x71); WAS 'c', 0x72);  WAS 'T', 0x99); END; ((char*)hero)[0x91] = 1; FILL; map->TeleportHeroToTeleporter(*(CThing*)thing); WAS 'p', 0x1000); WAS 'm', 0x71); WAS 'c', 0x72);  END; g_hero = 0; FILL; map->TeleportHeroToTeleporter(*(CThing*)thing); WAS 'p', 0x1000); WAS 'm', 0x71); WAS 'c', 0x72);  END;
    memset(hero, 0, sizeof hero); g_hero = hero; thing[0xe] = ~thing[0xe]; FILL; map->TeleportHeroToTeleporter(*(CThing*)thing); WAS 'p', 0x1000); WAS 'm', 0x71); WAS 'c', 0x72);  END; thing[0xe] = -1; g_pairs[1][0] = 0xde; FILL; map->TeleportHeroToTeleporter(*(CThing*)thing); WAS 'p', 0x1000); WAS 'm', 0x71); WAS 'c', 0x72);  WAS 'T', 0x13); END;
    thing[0x12] = (long)(g_pairs + 1); FILL; map->TeleportHeroToTeleporter(*(CThing*)thing); WAS 'p', 0x1000); WAS 'm', 0x71); WAS 'c', 0x72);  WAS 'T', 0x99); END;
    if (g_bad) { printf("005fbd20 FAIL\n"); return 1; }
    printf("005fbd20_TEST PASS\n");
    return 0;
}

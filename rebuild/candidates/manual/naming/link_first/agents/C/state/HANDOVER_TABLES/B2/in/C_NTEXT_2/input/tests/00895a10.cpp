// Behaviour test of 0x00895A10, run on the object of the row: the weight of the fish of the named kind from the inventory (type 0x11) of the living hero; 0 without hero, inventory or kind
#define ROW "00895a10"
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
static long* g_hero; static long g_index;
static long g_pairs[4][2];
static void Thing(long* thing, long type, long component)
{
    memset(thing, 0, 0x200); long p[4][2] = { { type - 1, 0x11 }, { type, component }, { type + 1, 0x12 }, { 0, 0x13 } }; memcpy(g_pairs, p, sizeof p); thing[0x11] = (long)g_pairs; thing[0x12] = (long)(g_pairs + 3); thing[0x13] = (long)(g_pairs + 4); thing[8 + type / 32] = 1l << type % 32;
}
class CGameScriptInterface;
class CCharString;
namespace NInventory { class CTCInventoryBase; }
class CDefinitionManager;
class CGameDefinitionManager;
class CPlayer;
class CThingPlayerCreature;
class CPlayerManager;
class CGameScriptInterface { public: virtual float GetBestFishWeight(CCharString const & a0) const;  friend int __cdecl ::main(); };
namespace NInventory { class CTCInventoryBase { public: float GetBestFishWeight(long a0) const;  friend int __cdecl ::main(); }; }
class CDefinitionManager { public: long GetDefGlobalIndexFromName(CCharString const & a0) const;  friend int __cdecl ::main(); };
class CGameDefinitionManager : public CDefinitionManager { public: static CGameDefinitionManager & __fastcall Get();  friend int __cdecl ::main(); };
class CPlayer { public: CThingPlayerCreature * GetPControlledCreature() const;  friend int __cdecl ::main(); };
class CPlayerManager { public: CPlayer & GetMainPlayer();  friend int __cdecl ::main(); };
float NInventory::CTCInventoryBase::GetBestFishWeight(long a0) const { Did('w', (long)this, a0); return 2.5f; }
long CDefinitionManager::GetDefGlobalIndexFromName(CCharString const & a0) const { Did('n', (long)this, (long)&a0); return g_index; }
CGameDefinitionManager & __fastcall CGameDefinitionManager::Get() { return *(CGameDefinitionManager*)0x74; }
CThingPlayerCreature * CPlayer::GetPControlledCreature() const { Did('c', (long)this); return (CThingPlayerCreature*)g_hero; }
CPlayer & CPlayerManager::GetMainPlayer() { Did('m', (long)this); return *(CPlayer*)0x72; }
int main()
{
    g_read = g_did = 0;
    static long hero[0x80], gsi[8]; gsi[5] = 0x71; const CGameScriptInterface* g = (const CGameScriptInterface*)gsi; g_hero = hero; long name; (void)name;

    Thing(hero, 0x11, 0x99); hero[0x24] = (long)0xfffffeff; g_index = 7; CHECK(g->CGameScriptInterface::GetBestFishWeight(*(const CCharString*)&name) == 2.5f); WAS 'm', 0x71); WAS 'c', 0x72); WAS 'n', 0x74, (long)&name); WAS 'w', 0x99, 7); END; g_index = 0; CHECK(g->CGameScriptInterface::GetBestFishWeight(*(const CCharString*)&name) == 0); g_read = 3; END; g_index = 7;
    g_pairs[1][1] = 0; CHECK(g->CGameScriptInterface::GetBestFishWeight(*(const CCharString*)&name) == 0); g_read = 2; END; g_pairs[1][0] = 0x12; CHECK(g->CGameScriptInterface::GetBestFishWeight(*(const CCharString*)&name) == 2.5f); g_read = 3; WAS 'w', 0x13, 7); END; hero[0x12] = (long)(g_pairs + 1); g_pairs[1][1] = 0x99; CHECK(g->CGameScriptInterface::GetBestFishWeight(*(const CCharString*)&name) == 2.5f); g_read = 3; WAS 'w', 0x99, 7); END;
    hero[8] = ~hero[8]; CHECK(g->CGameScriptInterface::GetBestFishWeight(*(const CCharString*)&name) == 0); g_read = 2; END; hero[8] = -1; ((char*)hero)[0x91] = 1; CHECK(g->CGameScriptInterface::GetBestFishWeight(*(const CCharString*)&name) == 0); g_read = 2; END; g_hero = 0; CHECK(g->CGameScriptInterface::GetBestFishWeight(*(const CCharString*)&name) == 0); g_read = 2; END;
    if (g_bad) { printf("00895a10 FAIL\n"); return 1; }
    printf("00895a10_TEST PASS\n");
    return 0;
}

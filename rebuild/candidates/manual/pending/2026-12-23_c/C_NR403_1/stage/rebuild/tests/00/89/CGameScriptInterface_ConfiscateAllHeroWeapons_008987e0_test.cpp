// Behaviour test for 0x008987E0 CGameScriptInterface::ConfiscateAllHeroWeapons() const, linked with the object of the row (the map search
// CVectorMap::LowerBound is the row's own copy): a living hero who uses the weapon inventory (type 19) loses its items, nothing else is touched.
#include <cstdio>
#include <cstring>

class CThingPlayerCreature;
class CPlayer { public: CThingPlayerCreature* GetPControlledCreature() const; };          // 0x00487DC0
class CPlayerManager { public: CPlayer& GetMainPlayer(); };                               // 0x00449970
class CGameScriptInterface { public: virtual void ConfiscateAllHeroWeapons() const; };
static char g_log[32]; static int g_n = 0; static const void* g_ptr[32]; static long g_arg[32];
static void Log(char what, const void* p, long arg) { if (g_n < 31) { g_log[g_n] = what; g_ptr[g_n] = p; g_arg[g_n++] = arg; g_log[g_n] = 0; } }
static int g_player, g_manager;
struct SEntry { long Type; const void* Component; };
struct SHero { unsigned char _00[0x20]; unsigned long Using[9]; SEntry* Start; SEntry* Finish; SEntry* End; unsigned char _50[0x91 - 0x50]; unsigned char State; unsigned char _92[6]; };
static SHero g_hero; static bool g_noHero = false;
CPlayer& CPlayerManager::GetMainPlayer() { Log('M', this, 0); return *(CPlayer*)&g_player; }
CThingPlayerCreature* CPlayer::GetPControlledCreature() const { Log('P', this, 0); return g_noHero ? 0 : (CThingPlayerCreature*)&g_hero; }
namespace NInventory { class CTCInventoryBase { public: void ConfiscateAllItems(); }; }
void NInventory::CTCInventoryBase::ConfiscateAllItems() { Log('I', this, 0); }
static int Fail(int line) { std::printf("FAIL line %d log %s\n", line, g_log); return 1; }
// the hero has components of the types 1, 2, 4 (hero stats), 16, 17 (inventory), 18 (clothing), 19 (weapons) and 40, each one an object of its own
static const long kTypes[8] = { 1, 2, 4, 16, 17, 18, 19, 40 }; static int g_component[9]; static SEntry g_entry[9];
static void* Component(long type) { for (int i = 0; i < 8; ++i) if (kTypes[i] == type) return &g_component[i]; return 0; }
static void* g_interface[8];
static void Prepare(unsigned long mask, unsigned char state)
{
    int i; std::memset(&g_hero, 0, sizeof g_hero); std::memset(g_entry, 0, sizeof g_entry); std::memset(g_interface, 0, sizeof g_interface);
    for (i = 1; i < 9; ++i) g_hero.Using[i] = 0xFFFFFFFF;                    // only the first word counts
    for (i = 0; i < 8; ++i) { g_entry[i].Type = kTypes[i]; g_entry[i].Component = &g_component[i]; }
    g_entry[8].Type = 0; g_entry[8].Component = &g_component[8];             // behind the end of the map
    g_hero.Using[0] = mask; g_hero.Start = g_entry; g_hero.Finish = g_entry + 8; g_hero.End = g_entry + 9; g_hero.State = state;
    g_interface[5] = &g_manager; g_n = 0; g_log[0] = 0;                     // PlayerManager stands at +0x14
}
#define CALL ((const CGameScriptInterface*)g_interface)->CGameScriptInterface::ConfiscateAllHeroWeapons();
static int Run(unsigned long mask, unsigned char state)
{
    bool taken = (mask & 0x80000) != 0 && !(state & 1);
    Prepare(mask, state);
    CALL
    if (g_ptr[0] != &g_manager || g_ptr[1] != &g_player) return __LINE__;
    if (std::strcmp(g_log, taken ? "MPI" : "MP") != 0) return __LINE__;
    return taken && g_ptr[2] != Component(19) ? __LINE__ : 0;
}
int main()
{
    int r;
    if ((r = Run(0x80000, 0)) != 0) return Fail(r);
    if ((r = Run(0xFFFFFFFF, 0xFE)) != 0) return Fail(r);                    // the other components and the other state bits do not matter
    if ((r = Run(~0x80000UL, 0)) != 0) return Fail(r);
    if ((r = Run(0xFFFFFFFF, 1)) != 0) return Fail(r);                       // dead
    Prepare(0xFFFFFFFF, 0); g_noHero = true;
    CALL
    if (std::strcmp(g_log, "MP") != 0) return Fail(__LINE__);
    g_noHero = false;
    {                                                                        // the used bit is set but the map has no such entry: the entry behind the map's end is taken
        Prepare(0x80000, 0); g_hero.Finish = g_entry + 6; g_hero.End = g_entry + 9;
        CALL
        if (std::strcmp(g_log, "MPI") != 0 || g_ptr[2] != &g_component[6]) return Fail(__LINE__);
        Prepare(0x80000, 0); g_entry[6].Type = 20;                          // the next type is larger: the end, not that entry
        CALL
        if (std::strcmp(g_log, "MPI") != 0 || g_ptr[2] != &g_component[8]) return Fail(__LINE__);
    }
    std::printf("CGameScriptInterface_008987e0_TEST PASS\n");
    return 0;
}

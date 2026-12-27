// Behaviour test for 0x005EC0F0, CTCTavernGame::EnterGame. It links the row's object (the unit of 0x005EB9E0), GetSubDef<CTavernGameDef> and the component search included.
// Expected: the game is being played in state 1 (greeting) and remembers the last state; the hero is not drawn and in limbo; the hero's game player gets this game, the quick access menu and
// the player's interface close, subtitles are allowed, the target highlight goes; the bet is at most the hero's money, the last bet is the def's smallest one; the counters are 0.
// With a pending quit the flag is taken back and LeaveGame (slot 30) runs instead of the change of state.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@EnterGame@8=?EnterGame@CTCTavernGame@@UAEXXZ")
#pragma comment(linker, "/alternatename:?QuitTavernGame@CTCAIScratchpad@@2_NA=_g_quit")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_component")
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A=_g_gui_pointer")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=@GetMainPlayer@4")
#pragma comment(linker, "/alternatename:?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ=@GetPControlledCreature@4")
#pragma comment(linker, "/alternatename:?SetInLimbo@CThing@@QAEX_N@Z=@SetInLimbo@12")
#pragma comment(linker, "/alternatename:?SetGame@CTCGamePlayer@@QAEXPAVCTCTavernGame@@@Z=@SetGame@12")
#pragma comment(linker, "/alternatename:?Deactivate@CTCQuickAccessMenu@@QAEXXZ=@Deactivate@4")
#pragma comment(linker, "/alternatename:?Close@CPlayerGui@@QAEX_N@Z=@Close@12")
#pragma comment(linker, "/alternatename:?ClearTargetingHighlight@CPlayerGui@@QAEXXZ=@ClearTargetingHighlight@4")
#pragma comment(linker, "/alternatename:?GetHeroStats@CTCTavernGame@@QAEXPAPAVCTCHeroStats@@@Z=@GetHeroStats@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringConstructor@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDestructor@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@GetPDefFromGlobalIndex@16")
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_Unexpected")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SetText@CSubtitleRenderer@@QAEXABVCFontBank@@ABVCWideString@@111KM_N2@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@PBG@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?PlaySoundW@CTCTavernGame@@IAEKABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetText@CTextEntry@NGameText@@QBE?AVCWideString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetPTextEntry@CDataBank@NGameText@@QBE?AV?$CIVCountedPointer@$$CBVCTextEntry@NGameText@@@@K_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetPGroupEntry@CDataBank@NGameText@@QBE?AV?$CIVCountedPointer@$$CBVCGroupEntry@NGameText@@@@K_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetAsRenderedThisFrame@CThing@@QAEXK@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetStateAfterYesNo@CTCTavernGame@@IAEXVCWideString@@0W4ETavernGameStates@1@01@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??H@YI?AVCWideString@@ABV0@0@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ToWideString@CCharString@@QBE?AVCWideString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SetStateAfterYesNoAlt@CTCTavernGame@@IAEXVCWideString@@0W4ETavernGameStates@1@0101@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetTextWithNarrator@CTCTavernGame@@QAE?AVCWideString@@K@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetText@CTCTavernGame@@QAE?AVCWideString@@K@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?PlayerHasBeenHit@CTCTavernGame@@QAE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?AddMode@CPlayer@@QAEXW4EPlayerMode@@_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetCurrentMode@CPlayer@@QBE?AW4EPlayerMode@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetPlayerManager@CTCBase@@IAEAAVCPlayerManager@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetPVillage@CTCVillageMember@@QBEPAVCTCVillage@@XZ=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
extern "C" void __fastcall EnterGame(void* game, int);
extern "C" bool g_quit; bool g_quit = false;

static void* g_game[0x100 / 4];
static unsigned char* const g_byte = (unsigned char*)g_game;
static void* g_owner[0x80 / 4];
static int g_bad, g_destroyed;
static int g_player, g_gamePlayer, g_menu, g_other;
static unsigned long g_hero[0x60 / 4];
static unsigned char g_gui[0x300];
static long g_stats[0x40 / 4];
static void* g_playerManager[1];
static void* g_componentData[0x40 / 4];
extern "C" void* g_component; void* g_component = g_componentData;
extern "C" void* g_gui_pointer[2]; void* g_gui_pointer[2] = { g_gui, 0 };
static char g_log[24]; static int g_n;
static void Log(char c) { if (g_n < 23) g_log[g_n++] = c; g_log[g_n] = 0; }
struct Entry { long Type; void* Component; };
static Entry g_entries[4] = { { 0x10, &g_other }, { 0xd0, &g_gamePlayer }, { 0xf6, &g_menu }, { 0xf8, &g_other } };
#define SUB_DEF_NAME "CTavernGameDef"
// the def class of the owner: slot 14 (+0x38) gives the entry of a sub def by its name, +0x1C is the definition manager
static long g_info[2] = { 4, 0 };                      // DefIndex
static int g_manager, g_lookups, g_strings;
static void* g_subDef[0x200 / 4];
static void* g_classTable[16];
static void* g_ownerDef[8];
static bool g_known = true;

extern "C" void* __fastcall StringConstructor(void** string, int, const char* text, long) { ++g_strings; *string = (void*)text; return string; }
extern "C" void __fastcall StringDestructor(void**) { --g_strings; }
static long* __fastcall GetPSubDefInfo(void* def, int, void** name)
{
    if (def != g_ownerDef || std::strcmp((const char*)*name, SUB_DEF_NAME) != 0) g_bad = 1;
    return g_known ? g_info : 0;
}
extern "C" void** __fastcall GetPDefFromGlobalIndex(void* manager, int, void** result, long index)
{
    ++g_lookups;
    if (manager != &g_manager || index != 4) g_bad = 1;
    *result = g_subDef; g_subDef[1] = (void*)((long)g_subDef[1] + 1);
    return result;
}
static void SetOwner()
{
    for (int i = 0; i < 16; ++i) g_classTable[i] = (void*)&Unexpected;
    g_classTable[14] = (void*)&GetPSubDefInfo;
    g_ownerDef[0] = g_classTable; g_ownerDef[7] = &g_manager;
}

static void __fastcall Destroy(void* def) { ++g_destroyed; if (def != g_subDef) g_bad = 1; }
static void* g_defTable[2] = { (void*)&Unexpected, (void*)&Destroy };
static void __fastcall SetAsDrawable(void* hero, int, bool drawable) { Log('d'); if (hero != g_hero || drawable) g_bad = 1; }
static void* g_heroTable[32];
static void __fastcall LeaveGame(void* game) { Log('L'); if (game != g_game || g_quit) g_bad = 1; }
static void* g_gameTable[40];

extern "C" void* __fastcall GetMainPlayer(void* manager) { if (manager != g_playerManager) g_bad = 1; return &g_player; }
extern "C" void* __fastcall GetPControlledCreature(void* player) { if (player != &g_player) g_bad = 1; return g_hero; }
extern "C" void __fastcall SetInLimbo(void* thing, int, bool limbo) { Log('l'); if (thing != g_hero || !limbo) g_bad = 1; }
extern "C" void __fastcall SetGame(void* gamePlayer, int, void* game) { Log('g'); if (gamePlayer != &g_gamePlayer || game != g_game) g_bad = 1; }
extern "C" void __fastcall Deactivate(void* menu) { Log('m'); if (menu != &g_menu) g_bad = 1; }
extern "C" void __fastcall Close(void* gui, int, bool flag) { Log('c'); if (gui != g_gui || flag) g_bad = 1; }
extern "C" void __fastcall ClearTargetingHighlight(void* gui) { Log('h'); if (gui != g_gui || g_gui[0x2bd] != 1) g_bad = 1; }
extern "C" void __fastcall GetHeroStats(void* game, int, void** stats) { Log('s'); if (game != g_game) g_bad = 1; *stats = g_stats; }

static bool Run(bool quit, long bet, long money, long references, int destroyed)
{
    std::memset(g_game, 0xAB, sizeof g_game); std::memset(g_gui, 0xAB, sizeof g_gui);
    g_game[0] = g_gameTable; g_game[1] = g_owner; g_game[0x34 / 4] = (void*)bet; g_game[0xc0 / 4] = (void*)3; g_game[0xc4 / 4] = (void*)2;
    g_owner[0x70 / 4] = g_ownerDef; g_stats[0x3c / 4] = money;
    g_subDef[0] = g_defTable; g_subDef[1] = (void*)references; g_subDef[0x110 / 4] = (void*)10;
    g_n = g_lookups = g_destroyed = 0; g_quit = quit;
    SetOwner();
    EnterGame(g_game, 0);
    if (g_bad || g_quit || g_lookups != 1 || g_strings != 0 || g_destroyed != destroyed || g_subDef[1] != (void*)references) return false;
    if (std::strcmp(g_log, quit ? "Ldlgmchs" : "dlgmchs") != 0) return false;
    for (int i = 0; i < (int)sizeof g_gui; ++i) if (g_gui[i] != (i == 0x2bd ? 1 : 0xAB)) return false;
    // the bytes: played +0x20, won +0x21, finished +0x28, a game played +0xD8
    if (g_byte[0x20] != 1 || g_byte[0x21] != 0 || g_byte[0x28] != 0 || g_byte[0xd8] != 0) return false;
    g_byte[0x20] = g_byte[0x21] = g_byte[0x28] = g_byte[0xd8] = 0xAB;
    for (int i = 0; i < 0x100 / 4; ++i) {
        void* want = (void*)0xABABABAB;
        switch (i * 4) {
        case 0x00: want = g_gameTable; break;
        case 0x04: want = g_owner; break;
        case 0x34: want = (void*)(bet > money ? money : bet); break;           // the bet
        case 0x38: want = (void*)10; break;                                    // the last bet
        case 0x3c: want = 0; break;                                            // the winnings
        case 0x40: want = (void*)money; break;
        case 0xa4: want = 0; break;                                            // rounds won in a row
        case 0xc0: want = (void*)(quit ? 3 : 1); break;                        // the state
        case 0xc4: want = (void*)(quit ? 2 : 3); break;                        // the state before
        }
        if (g_game[i] != want) { std::printf("word 0x%x\n", i * 4); return false; }
    }
    return true;
}

int main()
{
    for (int i = 0; i < 32; ++i) g_heroTable[i] = (void*)&Unexpected;
    for (int i = 0; i < 40; ++i) g_gameTable[i] = (void*)&Unexpected;
    g_heroTable[0x70 / 4] = (void*)&SetAsDrawable; g_gameTable[0x78 / 4] = (void*)&LeaveGame;
    g_componentData[0x1c / 4] = g_playerManager;
    g_hero[0] = (unsigned long)g_heroTable;
    g_hero[0x20 / 4 + (0xd0 >> 5)] |= 1UL << (0xd0 & 31); g_hero[0x20 / 4 + (0xf6 >> 5)] |= 1UL << (0xf6 & 31);      // the hero has both components
    g_hero[0x44 / 4] = (unsigned long)g_entries; g_hero[0x48 / 4] = (unsigned long)(g_entries + 4);
    if (!Run(false, 100, 75, 1, 0)) { std::printf("005ec0f0_TEST FAIL bet above the money (%s)\n", g_log); return 1; }
    if (!Run(false, 20, 75, 0, 1)) { std::printf("005ec0f0_TEST FAIL bet within the money (%s)\n", g_log); return 1; }
    if (!Run(true, 20, 75, 1, 0)) { std::printf("005ec0f0_TEST FAIL pending quit (%s)\n", g_log); return 1; }
    std::printf("005ec0f0_TEST PASS\n");
    return 0;
}

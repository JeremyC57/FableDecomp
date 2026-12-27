// Behaviour test for 0x008EF390, CTCTavernGameCoinBase::EnterGame. It links the row's object, GetSubDef<CTavernGameCoinBaseDef> included.
// Expected: the base EnterGame first; three pieces of the def's arrow model (+0x40) go to +0xF0, +0xF4 and +0xF8; the def gives back every reference and is destroyed
// only when the last one goes; nothing else in the game is written.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@EnterGame@8=?EnterGame@CTCTavernGameCoinBase@@UAEXXZ")
#pragma comment(linker, "/alternatename:?EnterGame@CTCTavernGame@@UAEXXZ=@BaseEnterGame@8")
#pragma comment(linker, "/alternatename:?CreateGamePiece@CTCTavernGame@@QAEPAVCThingObject@@J@Z=@CreateGamePiece@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringConstructor@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDestructor@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@GetPDefFromGlobalIndex@16")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
extern "C" void __fastcall EnterGame(void* game, int);

static void* g_game[0x140 / 4];
static void* g_owner[0x80 / 4];
static int g_bad, g_enters, g_pieces, g_destroyed;
static int g_piece[3];
#define SUB_DEF_NAME "CTavernGameCoinBaseDef"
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

extern "C" void __fastcall BaseEnterGame(void* game, int) { if (game != g_game || g_lookups || g_pieces) g_bad = 1; ++g_enters; }
extern "C" void* __fastcall CreateGamePiece(void* game, int, long model)
{
    if (game != g_game || model != 66 || g_pieces > 2 || g_enters != 1) { g_bad = 1; return 0; }
    return &g_piece[g_pieces++];
}

static bool Run(long references, int destroyed)
{
    std::memset(g_game, 0xAB, sizeof g_game); g_game[1] = g_owner; g_owner[0x70 / 4] = g_ownerDef;
    g_subDef[0] = g_defTable; g_subDef[1] = (void*)references; g_subDef[0x40 / 4] = (void*)66;
    g_enters = g_pieces = g_lookups = g_destroyed = 0;
    SetOwner();
    EnterGame(g_game, 0);
    if (g_bad || g_enters != 1 || g_pieces != 3 || g_lookups != 1 || g_strings != 0 || g_destroyed != destroyed || g_subDef[1] != (void*)references) return false;
    for (int i = 0; i < 0x140 / 4; ++i) {
        void* want = i == 1 ? (void*)g_owner : i >= 0xf0 / 4 && i <= 0xf8 / 4 ? (void*)&g_piece[i - 0xf0 / 4] : (void*)0xABABABAB;
        if (g_game[i] != want) { std::printf("word 0x%x\n", i * 4); return false; }
    }
    return true;
}

int main()
{
    if (!Run(1, 0)) { std::printf("008ef390_TEST FAIL def in use\n"); return 1; }
    if (!Run(0, 1)) { std::printf("008ef390_TEST FAIL last reference\n"); return 1; }
    std::printf("008ef390_TEST PASS\n");
    return 0;
}

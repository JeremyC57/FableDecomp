// Behaviour test for 0x007D7FD0, CTCTavernGameSpotTheAddition::EnterGame. It links the row's object, GetSubDef<CTavernGameSpotTheAdditionDef> included.
// Expected order: the base EnterGame, the game's def, the camera point of that def (+0x90), the class's own def, the piece of its pointer model (+0x64), the position of the
// piece. The time (+0xF4) is 0, the piece goes to +0x104, nothing else in the game is written; both defs give back every reference.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@EnterGame@8=?EnterGame@CTCTavernGameSpotTheAddition@@UAEXXZ")
#pragma comment(linker, "/alternatename:?EnterGame@CTCTavernGame@@UAEXXZ=@BaseEnterGame@8")
#pragma comment(linker, "/alternatename:?GetDef@CTCTavernGame@@QAEXPAV?$CDefPointer@$$CBVCTavernGameDef@@@@@Z=@GetDef@12")
#pragma comment(linker, "/alternatename:?GDefStringTable@@3VCDefStringTable@@A=_g_strings_table")
#pragma comment(linker, "/alternatename:?GetString@CDefStringTable@@QBE?AVCCharString@@J@Z=@GetString@16")
#pragma comment(linker, "/alternatename:?CameraUseCameraPoint@CTCTavernGame@@QAEXABVCCharString@@@Z=@CameraUseCameraPoint@12")
#pragma comment(linker, "/alternatename:?CreateGamePiece@CTCTavernGame@@QAEPAVCThingObject@@J@Z=@CreateGamePiece@12")
#pragma comment(linker, "/alternatename:?PositionMesh@CTCTavernGame@@SIXPAVCThing@@ABVC3DVector@@ABVCRightHandedSet@@1MM@Z=@PositionMesh@24")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringConstructor@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDestructor@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@GetPDefFromGlobalIndex@16")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
extern "C" void __fastcall EnterGame(void* game, int);
extern "C" int g_strings_table; int g_strings_table = 0;

static void* g_game[0x190 / 4];
static void* g_owner[0x80 / 4];
static void* g_gameDef[0x200 / 4];
static int g_bad, g_destroyed, g_gameDestroyed, g_piece;
static char g_log[16]; static int g_n;
static void Log(char c) { if (g_n < 15) g_log[g_n++] = c; g_log[g_n] = 0; }
#define SUB_DEF_NAME "CTavernGameSpotTheAdditionDef"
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
static void __fastcall DestroyGameDef(void* def) { ++g_gameDestroyed; if (def != g_gameDef) g_bad = 1; }
static void* g_defTable[2] = { (void*)&Unexpected, (void*)&Destroy };
static void* g_gameDefTable[2] = { (void*)&Unexpected, (void*)&DestroyGameDef };

extern "C" void __fastcall BaseEnterGame(void* game, int) { Log('E'); if (game != g_game) g_bad = 1; }
extern "C" void __fastcall GetDef(void* game, int, void** out)
{
    Log('G');
    if (game != g_game || *out != 0) g_bad = 1;
    *out = g_gameDef; g_gameDef[1] = (void*)((long)g_gameDef[1] + 1);
}
extern "C" void** __fastcall GetString(void* table, int, void** result, long id)
{
    Log('S'); ++g_strings;
    if (table != &g_strings_table || id != 12) g_bad = 1;
    *result = (void*)"CAMERA"; return result;
}
extern "C" void __fastcall CameraUseCameraPoint(void* game, int, void** name) { Log('C'); if (game != g_game || std::strcmp((const char*)*name, "CAMERA") != 0) g_bad = 1; }
extern "C" void* __fastcall CreateGamePiece(void* game, int, long model) { Log('P'); if (game != g_game || model != 77 || g_lookups != 1) g_bad = 1; return &g_piece; }
extern "C" void __fastcall PositionMesh(void* thing, const void* position, const void* orientation, const float* offset, float scale, float angle)
{
    Log('M');
    if (thing != &g_piece || position != (char*)g_game + 0x165 || orientation != (char*)g_game + 0x14d) g_bad = 1;
    if (offset[0] != 0.0f || offset[1] != 0.0f || offset[2] != 0.25f || scale != 0.0f || angle != 0.0f) g_bad = 1;
}

static bool Run(long references, int destroyed, long gameReferences, int gameDestroyed)
{
    std::memset(g_game, 0xAB, sizeof g_game); g_game[1] = g_owner; g_owner[0x70 / 4] = g_ownerDef;
    float height = 0.25f;
    g_subDef[0] = g_defTable; g_subDef[1] = (void*)references; g_subDef[0x64 / 4] = (void*)77; std::memcpy(&g_subDef[0x68 / 4], &height, 4);
    g_gameDef[0] = g_gameDefTable; g_gameDef[1] = (void*)gameReferences; g_gameDef[0x90 / 4] = (void*)12;
    g_n = g_lookups = g_destroyed = g_gameDestroyed = 0;
    SetOwner();
    EnterGame(g_game, 0);
    if (g_bad || std::strcmp(g_log, "EGSCPM") != 0 || g_lookups != 1 || g_strings != 0) return false;
    if (g_destroyed != destroyed || g_subDef[1] != (void*)references || g_gameDestroyed != gameDestroyed || g_gameDef[1] != (void*)gameReferences) return false;
    for (int i = 0; i < 0x190 / 4; ++i) {
        void* want = i == 1 ? (void*)g_owner : i == 0xf4 / 4 ? 0 : i == 0x104 / 4 ? (void*)&g_piece : (void*)0xABABABAB;
        if (g_game[i] != want) { std::printf("word 0x%x\n", i * 4); return false; }
    }
    return true;
}

int main()
{
    if (!Run(1, 0, 1, 0)) { std::printf("007d7fd0_TEST FAIL defs in use (%s)\n", g_log); return 1; }
    if (!Run(0, 1, 1, 0)) { std::printf("007d7fd0_TEST FAIL last reference of the own def (%s)\n", g_log); return 1; }
    if (!Run(1, 0, 0, 1)) { std::printf("007d7fd0_TEST FAIL last reference of the game's def (%s)\n", g_log); return 1; }
    std::printf("007d7fd0_TEST PASS\n");
    return 0;
}

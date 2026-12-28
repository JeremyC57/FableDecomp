// Behaviour test for 0x008CCD70, CCreatureAction_BalverineCorneredJumpIntoSky::FinishAction. It links the row's object, GetSubDef<CBalverineBattleDef> (0x008CD0D0) included.
// Always: the base first, then the creature may be willed again, may be pushed by the hero (slot 84) and is fully visible.
// Only when the jump has a length (+0x10 not negative) and ran it (+0x1C): a creature with a living target is put at EndPos (slot 31) and turned to the
// target in the plane (slot 75); a creature with a mode manager gets an intangible mode for the TimeInTrees of its def, 5 seconds without that def, which
// ends with the drop out of the sky, at the target when that lives; at last the particles of the creature are taken off, when it has the component.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@FinishAction@8=?FinishAction@CCreatureAction_BalverineCorneredJumpIntoSky@@UAEXXZ")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetPItem@4")
#pragma comment(linker, "/alternatename:?DetachParticles@CTCParticleAttacher@@QAEXXZ=@DetachParticles@4")
#pragma comment(linker, "/alternatename:?AddMode@CTCCreatureModeManager@@QAE_NV?$CCountedPointer@VCModeBase@CTCCreatureModeManager@@@@@Z=@AddMode@16")
#pragma comment(linker, "/alternatename:??0CCreatureAction_BalverineDropInFromSky@@QAE@AAVCThingCreatureBase@@@Z=@DropIn@12")
#pragma comment(linker, "/alternatename:??0CCreatureAction_BalverineDropInFromSky@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z=@DropInAt@16")
#pragma comment(linker, "/alternatename:??0CModeIntangible@NCreatureMode@@QAE@AAVCThing@@MPAVCCreatureActionBase@@@Z=@Intangible@20")
#pragma comment(linker, "/alternatename:?AccurateNormalise@C3DVector@@QAEAAV1@XZ=@AccurateNormalise@4")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@GetPos@4")
#pragma comment(linker, "/alternatename:?SetAlpha@CTCGraphicAppearance@NGraphicAppearance@@QAEXE@Z=@SetAlpha@12")
#pragma comment(linker, "/alternatename:?SetThingAsNotBloodyWillableAtAll@CTCWillResponse@@SIXPAVCThing@@_N@Z=@SetNotWillable@8")
#pragma comment(linker, "/alternatename:?FinishAction@CCombatActionBase@@MAEXXZ=@BaseFinishAction@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringConstructor@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDestructor@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@GetPDefFromGlobalIndex@16")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Entry { long Key; void* Component; };
extern "C" void __fastcall FinishAction(void* action, int);

static void* g_action[0x118 / 4]; static void* g_creature[0xA0 / 4]; static void* g_target[0xA0 / 4];
static float g_creaturePos[3] = { 1.0f, 2.0f, 3.0f }, g_targetPos[3] = { 4.0f, 6.0f, 9.0f }, g_endPos[3];
static void* g_physicsTable[96]; static void* g_physics = g_physicsTable;
static int g_graphic, g_modes, g_particles, g_other, g_bad, g_destroyed;
static Entry g_entries[4] = { { 0x30, &g_other }, { 0x31, &g_modes }, { 0x82, &g_particles }, { 0x83, &g_other } };
static char g_log[32]; static int g_n;
static void Log(char c) { if (g_n < 31) g_log[g_n++] = c; g_log[g_n] = 0; }
#define SUB_DEF_NAME "CBalverineBattleDef"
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

static char g_blocks[4][0x120]; static unsigned g_sizes[4]; static int g_news;
void* operator new(size_t size) { if (g_news > 3 || size > 0x114) { Unexpected(); } g_sizes[g_news] = size; return g_blocks[g_news++]; }
static void* g_nextAction; static float g_time;

static void __fastcall Destroy(void* def) { ++g_destroyed; if (def != g_subDef) g_bad = 1; }
static void* g_defTable[2] = { (void*)&Unexpected, (void*)&Destroy };
extern "C" void* __fastcall GetPItem(void** pointer) { if (pointer != &g_action[2] && pointer != &g_action[0xA8 / 4]) g_bad = 1; return pointer[1]; }
extern "C" void __fastcall BaseFinishAction(void* action) { Log('B'); if (action != g_action) g_bad = 1; }
extern "C" void __fastcall SetNotWillable(void* thing, bool notWillable) { Log('W'); if (thing != g_creature || notWillable) g_bad = 1; }
extern "C" void __fastcall SetAlpha(void* graphic, int, unsigned char alpha) { Log('A'); if (graphic != &g_graphic || alpha != 0xFF) g_bad = 1; }
static void __fastcall SetAsPushableByHero(void* physics, int, bool pushable) { Log('P'); if (physics != &g_physics || !pushable) g_bad = 1; }
static void __fastcall ResetPosition(void* physics, int, const float* position) { Log('E'); if (physics != &g_physics || position != g_endPos) g_bad = 1; }
static void __fastcall SetRHSet(void* physics, int, const float* set)
{
    Log('T'); static const float want[6] = { 0.0f, 0.0f, 1.0f, 30.0f, 40.0f, 0.0f };      // Up, Forward (the stand-in below makes it ten times as long)
    if (physics != &g_physics || std::memcmp(set, want, sizeof want) != 0) g_bad = 1;
}
extern "C" const float* __fastcall GetPos(void* thing) { if (thing != g_creature && thing != g_target) g_bad = 1; return thing == g_creature ? g_creaturePos : g_targetPos; }
extern "C" float* __fastcall AccurateNormalise(float* v) { v[0] *= 10.0f; v[1] *= 10.0f; v[2] *= 10.0f; return v; }
extern "C" void* __fastcall DropIn(void* action, int, void* owner) { Log('d'); if (owner != g_creature) g_bad = 1; g_nextAction = action; return action; }
extern "C" void* __fastcall DropInAt(void* action, int, void* owner, void* target) { Log('D'); if (owner != g_creature || target != g_target) g_bad = 1; g_nextAction = action; return action; }
extern "C" void* __fastcall Intangible(void* mode, int, void* thing, float time, void* action) { Log('I'); if (thing != g_creature || action != g_nextAction || !action) g_bad = 1; g_time = time; return mode; }
extern "C" bool __fastcall AddMode(void* modes, int, void* mode, long* info) { Log('M'); if (modes != &g_modes || (mode != g_blocks[0] && mode != g_blocks[1]) || mode == g_nextAction || info[0] != 1) g_bad = 1; return true; }
extern "C" void __fastcall DetachParticles(void* particles) { Log('X'); if (particles != &g_particles) g_bad = 1; }

enum { NO_TARGET, LIVING_TARGET, DEAD_TARGET };
static bool Run(const char* what, long total, long run, int target, bool modes, bool particles, bool known, long references, float time, int destroyed, const char* log)
{
    std::memset(g_action, 0xCD, sizeof g_action); g_action[3] = g_creature; g_action[4] = (void*)total; g_action[7] = (void*)run; g_action[0xAC / 4] = target == NO_TARGET ? 0 : g_target; g_action[0x114 / 4] = g_endPos;
    void* before[0x118 / 4]; std::memcpy(before, g_action, sizeof before);
    ((unsigned char*)g_target)[0x91] = target == DEAD_TARGET ? 0x0D : 0x0C;
    g_creature[0x24 / 4] = (void*)(modes ? 0x20000 : 0); g_creature[0x30 / 4] = (void*)(particles ? 4 : 0);
    float inTrees = 7.5f; g_known = known; g_subDef[0] = g_defTable; g_subDef[1] = (void*)references; std::memcpy(&g_subDef[0x44 / 4], &inTrees, 4);
    g_n = 0; g_log[0] = 0; g_news = 0; g_time = 0.0f; g_nextAction = 0; g_destroyed = g_lookups = g_strings = 0; SetOwner();
    FinishAction(g_action, 0);
    bool good = !g_bad && std::strcmp(g_log, log) == 0 && g_time == time && g_destroyed == destroyed && g_strings == 0 && g_subDef[1] == (void*)references && std::memcmp(before, g_action, sizeof before) == 0;
    if (good && time != 0.0f) {
        int a = g_nextAction == g_blocks[0] ? 0 : 1; good = g_nextAction == g_blocks[a] && g_sizes[a] == 0x114 && g_sizes[1 - a] == 0x44 && g_news == 3;   // the action, the mode, the mode's counter
    } else good = good && g_news == 0;
    if (!good) std::printf("008ccd70_TEST FAIL %s (%s)\n", what, g_log);
    return good;
}

int main()
{
    for (int i = 0; i < 96; ++i) g_physicsTable[i] = (void*)&Unexpected;
    g_physicsTable[84] = (void*)&SetAsPushableByHero; g_physicsTable[31] = (void*)&ResetPosition; g_physicsTable[75] = (void*)&SetRHSet;
    g_creature[0x60 / 4] = &g_physics; g_creature[0x64 / 4] = &g_graphic; g_creature[0x70 / 4] = g_ownerDef;
    g_creature[0x44 / 4] = g_entries; g_creature[0x48 / 4] = g_entries + 4; g_creature[0x4C / 4] = g_entries + 4;
    if (!Run("jump without a length", -1, 5, LIVING_TARGET, true, true, true, 1, 0.0f, 0, "BWPA")
        || !Run("jump broken off", 10, 9, LIVING_TARGET, true, false, true, 1, 0.0f, 0, "BWPA")
        || !Run("full jump, living target", 10, 10, LIVING_TARGET, true, true, true, 1, 7.5f, 0, "BWPAETDIMX")
        || !Run("last reference of the def", 0, 0, LIVING_TARGET, true, false, true, 0, 7.5f, 1, "BWPAETDIM")
        || !Run("no target, no def", 10, 12, NO_TARGET, true, true, false, 1, 5.0f, 0, "BWPAdIMX")
        || !Run("dead target", 10, 10, DEAD_TARGET, true, false, true, 1, 7.5f, 0, "BWPAdIM")
        || !Run("no mode manager", 10, 10, LIVING_TARGET, false, true, true, 1, 0.0f, 0, "BWPAETX")) return 1;
    std::printf("008ccd70_TEST PASS\n");
    return 0;
}

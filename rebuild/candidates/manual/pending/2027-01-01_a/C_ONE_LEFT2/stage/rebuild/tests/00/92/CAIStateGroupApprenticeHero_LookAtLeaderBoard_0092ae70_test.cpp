// Behaviour test for 0x0092AE70 CAIStateGroup_ApprenticeHero::LookAtLeaderBoard: links the row's object. The creature walks to the middle of the marker (up to 0.5), looks at the leaderboard and plays the map table animation; each step has to be finished before the next. A board in use, a missing board or a missing marker counts as done.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@Point@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@Make@16")
#pragma comment(linker, "/alternatename:??0CCreatureAction_FireMissileWeapon@@QAE@AAVCThingCreatureBase@@PBVCThing@@@Z=_Never")
#pragma comment(linker, "/alternatename:??0CCreatureAction_PlayCombatAnimation@@QAE@AAVCThingCreatureBase@@ABVCCharString@@_N@Z=@Play@20")
#pragma comment(linker, "/alternatename:??0CCreatureAction_ReloadMissileWeapon@@QAE@AAVCThingCreatureBase@@@Z=_Never")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@Drop@4")
#pragma comment(linker, "/alternatename:??1CCombatActionBase@@UAE@XZ=@Gone@4")
#pragma comment(linker, "/alternatename:??1CCreatureActionBase@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??1CCreatureAction_FireMissileWeapon@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@PBD@Z=_Never")
#pragma comment(linker, "/alternatename:??9CCharString@@QBE_NPBD@Z=_Never")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@$$CBVCThing@@@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:?AIAction_DoNothing@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@XZ=_Never")
#pragma comment(linker, "/alternatename:?AIAction_LookAtPos@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@VC3DVector@@JM@Z=_Never")
#pragma comment(linker, "/alternatename:?AIAction_LookAtThing@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@V?$CIntelligentPointer@$$CBVCThing@@@@JM@Z=@Look@28")
#pragma comment(linker, "/alternatename:?AIAction_MinionWander@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EMovementType@@PAVCThingBuilding@@@Z=_Never")
#pragma comment(linker, "/alternatename:?AIAction_MoveToPos@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@VC3DVector@@AA_NW4EMovementType@@_N4PBVCThing@@4M@Z=_Never")
#pragma comment(linker, "/alternatename:?AIAction_MoveToPosProximity@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@VC3DVector@@MAA_NW4EMovementType@@_N44PBVCThing@@4M@Z=@Move@60")
#pragma comment(linker, "/alternatename:?AIAction_PerformActionAndWait@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@ABVCCreatureActionBase@@_N@Z=@Perform@16")
#pragma comment(linker, "/alternatename:?CreateItem@CAIStateGroupBase@@IAEXABVCCharString@@0@Z=_Never")
#pragma comment(linker, "/alternatename:?DestroyItem@CAIStateGroupBase@@IAEXABVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?GFROR13@@YIJK@Z=_Never")
#pragma comment(linker, "/alternatename:?GetBoundingInfo@CTCPhysicsBase@@QBEXAAVC3DVector@@AAM@Z=@Bounds@16")
#pragma comment(linker, "/alternatename:?GetDummy@CAIStateGroup_ApprenticeHero@@IAE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?GetObjectWithScriptName@CAIStateGroup_ApprenticeHero@@IAEPAVCThingGameObject@@ABVCCharString@@@Z=@Object@12")
#pragma comment(linker, "/alternatename:?GetPWorldSeed@CAIStateGroupBase@@IBEPAKXZ=_Never")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=_Never")
#pragma comment(linker, "/alternatename:?IsDummyTypeLegal@CAIStateGroup_ApprenticeHero@@IAE_NJ@Z=_Never")
#pragma comment(linker, "/alternatename:?MoveToAppropriateDummy@CAIStateGroup_ApprenticeHero@@IAE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@Item@12")
#pragma comment(linker, "/alternatename:?g_LeaderboardInUse@@3_NA=_g_used")
#pragma comment(linker, "/alternatename:@Row@4=?LookAtLeaderBoard@CAIStateGroup_ApprenticeHero@@IAE_NXZ")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Never() { printf("a function that this row does not call\n"); exit(1); }
static char g_self[0x40], g_brain[0x40], g_creature[4], g_board[0x80], g_marker[0x80], g_physics[4]; static void *g_foundBoard, *g_foundMarker; static int g_strings, g_pointers, g_finds, g_step, g_stop, g_actions; static const void *g_action, *g_pointer; extern "C" { bool g_used; }
extern "C" void* __fastcall Make(const char** self, int, const char* text, long length) { WANT(length == -1); *self = text; ++g_strings; return self; }
extern "C" void __fastcall Drop(const char** self) { *self = "gone"; --g_strings; }
extern "C" void* __fastcall Object(void* self, int, const char* const* name) { WANT(self == g_self && g_step == 0 && (strcmp(*name, "Leaderboard") == 0 || strcmp(*name, "LeaderboardMarker") == 0)); bool board = strcmp(*name, "Leaderboard") == 0; g_finds += board ? 1 : 16; return board ? g_foundBoard : g_foundMarker; }
extern "C" void __fastcall Bounds(const void* self, int, float* centre, float* radius) { WANT(self == g_physics && g_step == 0); centre[0] = 11; centre[1] = 12; centre[2] = 13; *radius = 99; }
struct Vector { float X, Y, Z; }; struct Pointer { const void* table; const void* item; };
extern "C" long __fastcall Move(void* self, int, long repeat, Vector to, float near_, bool* reached, long movement, unsigned long one, unsigned long two, unsigned long three, const void* thing, unsigned long four, float distance)
{ WANT(self == g_self && repeat == 1 && to.X == 11 && to.Y == 12 && to.Z == 13 && near_ == 0.5f && reached != 0 && movement == 3 && (one & 0xff) == 1 && (two & 0xff) == 0 && (three & 0xff) == 1 && !thing && (four & 0xff) == 1 && distance == 0 && g_step == 0); *reached = false; return ++g_step == g_stop ? 1 : 2; }
extern "C" void* __fastcall Point(Pointer* self) { ++g_pointers; self->table = self->item = 0; g_pointer = self; return self; }
extern "C" void __fastcall Item(Pointer* self, int, const void* item) { WANT(self == g_pointer && self->table != 0 && !self->item); self->item = item; }
extern "C" long __fastcall Look(void* self, int, long repeat, Pointer at, long part, float fov) { WANT(self == g_self && repeat == 1 && &at == g_pointer && at.item == g_board && part == 0xb && fov == 0.01f && g_step == 1); --g_pointers; return ++g_step == g_stop ? 3 : 2; }
extern "C" void* __fastcall Play(void* self, int, void* creature, const char* const* name, unsigned long flag) { WANT(creature == g_creature && strcmp(*name, "ST_TRAINEE_LOOK_AT_MAP_TABLE") == 0 && (flag & 0xff) == 1); ++g_actions; return (void*)(g_action = self); }
extern "C" void __fastcall Gone(void* self) { WANT(self == g_action); --g_actions; }
extern "C" long __fastcall Perform(void* self, int, const void* action, unsigned long flag) { WANT(self == g_self && action == g_action && g_actions == 1 && (flag & 0xff) == 0 && g_step == 2); return ++g_step == g_stop ? 1 : 2; }
extern "C" bool __fastcall Row(void* self);
int main()
{
    At<void*>(g_self, 4) = g_brain; At<void*>(g_brain, 0x18) = g_creature; At<void*>(g_marker, 0x60) = g_physics;
    for (int k = 0; k < 8; ++k) { g_used = (k & 4) != 0; g_foundBoard = k & 1 ? g_board : 0; g_foundMarker = k & 2 ? g_marker : 0; if (k == 3) continue; g_finds = 0; WANT(Row(g_self) && g_step == 0 && g_strings == 0 && g_finds == (g_used ? 0 : 17)); }
    g_used = false; g_foundBoard = g_board; g_foundMarker = g_marker;
    for (g_stop = 0; g_stop < 4; ++g_stop) { g_step = 0; WANT(Row(g_self) == (g_stop == 0)); WANT(g_step == (g_stop ? g_stop : 3) && g_strings == 0 && g_actions == 0 && g_pointers == 0); }
    printf(g_bad ? "0092ae70_TEST FAIL\n" : "0092ae70_TEST PASS\n");
    return g_bad ? 1 : 0;
}

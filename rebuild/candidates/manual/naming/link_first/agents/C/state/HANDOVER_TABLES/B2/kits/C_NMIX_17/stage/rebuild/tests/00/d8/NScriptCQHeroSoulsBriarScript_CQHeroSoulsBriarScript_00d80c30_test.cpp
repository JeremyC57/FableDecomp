// Behaviour test for 0x00D80C30: the constructor of NScript::CQ_HeroSoulsBriarScript -- keeps the data and the game, makes the empty handle, the empty map and the two timers
// The whole object, the head node of the map, the order of the calls.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static int g_fill = 0x5A; static void FillStack() { char area[0x400]; memset(area, g_fill, sizeof area); }                  // what lies below the stack pointer is known at each call
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??1CBaseObject@@MAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CQ_HeroSoulsBriarScript@NScript@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CScriptBase@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:?AskHeroQuestion@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDABVCCharString@@22_N3@Z=_Unused")
#pragma comment(linker, "/alternatename:?ClearAllActions@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ClearAllActionsIncludingLoopingAnimations@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ClearCommands@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Converse@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@PBD@Z=_Unused")
#pragma comment(linker, "/alternatename:?DropGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?FireProjectileWeaponAtTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?FollowPreCalculatedRoute@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@W4EScriptEntityMoveType@@_N2@Z=_Unused")
#pragma comment(linker, "/alternatename:?FollowThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@M_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetScriptThing@CScriptGameResourceObjectScriptedThingBase@@UBE?AVCScriptThing@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?Init@CQ_HeroSoulsBriarScript@NScript@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Init@CScriptBase@@MAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsFollowActionRunning@CScriptGameResourceObjectScriptedThingBase@@UBE_NABVCScriptThing@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsPerformingScriptTask@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?Main@CQ_HeroSoulsBriarScript@NScript@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Main@CScriptBase@@MAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?MoveToAndPickUpGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXAAVCScriptThing@@W4EScriptEntityMoveType@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?MoveToPosition@CScriptGameResourceObjectScriptedThingBase@@UAEXABVC3DVector@@MW4EScriptEntityMoveType@@_N2@Z=_Unused")
#pragma comment(linker, "/alternatename:?MoveToThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@MW4EScriptEntityMoveType@@_N222@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnPersist@CQ_HeroSoulsBriarScript@NScript@@UAEXAAVCPersistContext@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnPersist@CScriptBase@@UAEXAAVCPersistContext@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?PerformExpression@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@ABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?PlayAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@_N111111@Z=_Unused")
#pragma comment(linker, "/alternatename:?PlayCombatAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@_N11111@Z=_Unused")
#pragma comment(linker, "/alternatename:?PlayLoopingAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@J_N111111@Z=_Unused")
#pragma comment(linker, "/alternatename:?RegisterMain@CQ_HeroSoulsBriarScript@NScript@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?RegisterMain@CScriptBase@@MAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@KW4ETextGroupSelectionMethod@@_N22@Z=_Unused")
#pragma comment(linker, "/alternatename:?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDW4ETextGroupSelectionMethod@@_N33@Z=_Unused")
#pragma comment(linker, "/alternatename:?StopFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SummonerLightningOrbAttackTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?UnsheatheWeapons@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Validate@CBaseObject@@UBEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Validate@CScriptGameResourceObjectScriptedThingBase@@MBEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Wait@CScriptGameResourceObjectScriptedThingBase@@UAEXM@Z=_Unused")
#pragma comment(linker, "/alternatename:?WaitForEntityToFinishPerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@@Z=_Unused")
#pragma comment(linker, "/alternatename:?WaitWhilePerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unused")
static void LogF(const char* format, ...) { char line[200]; va_list v; va_start(v, format); vsprintf(line, format, v); va_end(v); Log(line); }

extern "C" { void* g_game; }
#pragma comment(linker, "/alternatename:?pDSTGame@@3PAVCGameScriptInterfaceBase@@A=_g_game")
static void* g_object; static void* g_slots[918]; static int g_timer;
static long __fastcall Wrong(void*) { CHECK(!"slot"); exit(1); return 0; }
static long __fastcall Register(void* self) { CHECK(self == g_object); LogF("timer"); return 70 + ++g_timer; }
static char g_self[0x100];
extern "C" void* __fastcall MakeBase(void* self) { CHECK(self == g_self); At<long>(self, 0) = 1; Log("base"); return self; }
#pragma comment(linker, "/alternatename:??0CScriptBase@@QAE@XZ=@MakeBase@4")
extern "C" void* __fastcall Function(void* self, void* edx, void* data, void* game);
#pragma comment(linker, "/alternatename:@Function@16=??0CQ_HeroSoulsBriarScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z")

extern "C" void* __fastcall MakeHandle(void* self) { LogF("handle%x", (char*)self - g_self); return self; }
#pragma comment(linker, "/alternatename:??0CBaseObject@@IAE@XZ=@MakeHandle@4")
int main()
{
    for (int i = 0; i < 918; ++i) g_slots[i] = (void*)Wrong; g_slots[87] = (void*)Register; static void* object; object = g_slots; g_game = &object; g_object = &object;
    memset(g_self, 0x5A, sizeof g_self); void* dirty = malloc(0x18); memset(dirty, 0x5A, 0x18); free(dirty); char data[1], game[1]; CHECK((FillStack(), Function)(g_self, 0, data, game) == g_self); EXPECT("base handle4c timer timer ");
    char want[0x100]; memcpy(want, g_self, sizeof want); memset(want + 4, 0x5A, sizeof want - 4); CHECK(At<long>(g_self, 0) != 1 && At<long>(g_self, 0) != 0x5A5A5A5A && At<long>(g_self, 0x4C) != 0x5A5A5A5A && At<long>(g_self, 0x4C) != At<long>(g_self, 0)); At<void*>(want, 0x40) = game; At<void*>(want, 0x44) = data; At<long>(want, 0x4C) = At<long>(g_self, 0x4C); At<long>(want, 0x54) = At<long>(want, 0x58) = 0;
    char* head = At<char*>(g_self, 0x5C); At<char*>(want, 0x5C) = head; At<long>(want, 0x60) = 0; At<long>(want, 0x68) = 71; At<long>(want, 0x6C) = 72; CHECK(!memcmp(g_self, want, sizeof want)); CHECK(head[0] == 0 && At<void*>(head, 4) == 0 && At<char*>(head, 8) == head && At<char*>(head, 0xC) == head);
    printf(g_fails ? "00d80c30_TEST FAIL\n" : "00d80c30_TEST PASS\n");
    return g_fails ? 1 : 0;
}

// Behaviour test for 0x0076C810: CTCEnemy::SetFaction(faction) -- looks the named faction up in the faction manager of the world and keeps it
// Two factions and none.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_Unused")
#pragma comment(linker, "/alternatename:??0CTCBase@@QAE@AAVCThing@@@Z=_Unused")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CTCBase@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??_GCTCEnemy@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?BulletTimeFrameUpdate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ConstructFromParams@CTCBase@@UAEXABVCTCParamsBase@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Copy@CTCBase@@UAEXABV1@@Z=_Unused")
#pragma comment(linker, "/alternatename:?DrawPreparePrimitivesForRendering@CTCBase@@UAEXABVCEnginePrimitivePrepareInfo@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?FrameUpdate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?GDefStringTable@@3VCDefStringTable@@A=_Unused")
#pragma comment(linker, "/alternatename:?GetClassTypeName@CTCEnemy@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetDefNameFromGlobalIndex@CDefinitionManager@@QBE?AVCDefString@@J@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetInterfaceType@CTCEnemy@@UBE?AW4ETCInterfaceType@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetString@CDefStringTable@@QBE?AVCCharString@@J@Z=_Unused")
#pragma comment(linker, "/alternatename:?GlobalUpdate@CTCBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?HandleMessage@CTCBase@@UAEXABVCMessageBase@NTCMessages@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?HasFrameUpdate@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?InitialActivate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsComponentSerialisable@CTCEnemy@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsCopyable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsDriver@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsFreeForDeletion@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSerialisableForHeroState@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSerialiseCreatable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnCreate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnDie@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnInitialActivate@CTCEnemy@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnKill@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnLevelUnload@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnRemove@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnSerialise@CTCEnemy@@MAEXAAVCPersistContext@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnSetInLimbo@CTCBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?RenderUpdate@CTCBase@@UAEXM@Z=_Unused")
#pragma comment(linker, "/alternatename:?Validate@CTCBase@@UBE_NAAVCCharString@@@Z=_Unused")
extern "C" void __fastcall Function(void* self, void* edx, const void* name);
#pragma comment(linker, "/alternatename:@Function@12=?SetFaction@CTCEnemy@@QAEXABVCCharString@@@Z")
static char g_self[0x20], g_world[0x60], g_factions[4], g_name[4]; static void* g_found;
extern "C" void* __fastcall PeekWorld(const void* self) { CHECK(self == g_self); return g_world; }
extern "C" void* __fastcall GetFaction(const void* factions, void*, const void* name) { CHECK(factions == g_factions && name == g_name); return g_found; }
#pragma comment(linker, "/alternatename:?PeekWorld@CTCBase@@IBEABVCWorld@@XZ=@PeekWorld@4")
#pragma comment(linker, "/alternatename:?GetPFaction@CFactionManager@@QBEPAVCFaction@@ABVCCharString@@@Z=@GetFaction@12")
int main()
{
    At<void*>(g_world, 0x54) = g_factions;
    for (int k = 0; k < 3; ++k) { g_found = k ? g_world + k : 0; memset(g_self, 0x5A, sizeof g_self); char after[sizeof g_self]; memcpy(after, g_self, sizeof after); At<void*>(after, 0x18) = g_found; Function(g_self, 0, g_name); CHECK(!memcmp(after, g_self, sizeof after)); }
    printf(g_fails ? "0076c810_TEST FAIL\n" : "FACTION_OK\n");
    return g_fails ? 1 : 0;
}

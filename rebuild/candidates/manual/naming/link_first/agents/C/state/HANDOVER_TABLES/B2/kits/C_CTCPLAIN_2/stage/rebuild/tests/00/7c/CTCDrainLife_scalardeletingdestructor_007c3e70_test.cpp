// Behaviour test for 0x007C3E70, CTCDrainLife's deleting destructor (slot 0 of its class table). It links the row's own object.
// Expected from the code of Fable.exe: the destructor of CTCDrainLife for the same object, first; then operator delete for it when bit 0 of the flags is set, whatever the other bits are;
// the object as result. The destructor and operator delete are stand-ins that note their turn.
#include <stdio.h>
#include <string.h>
static char g_object[0x80], g_log[64]; static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void* __fastcall Function(void* object, void* edx, unsigned int flags);
#pragma comment(linker, "/alternatename:@Function@12=??_GCTCDrainLife@@UAEPAXI@Z")
extern "C" void __fastcall Destructor(void* object) { CHECK(object == g_object); strcat(g_log, "destructor "); }
#pragma comment(linker, "/alternatename:??1CTCDrainLife@@UAE@XZ=@Destructor@4")
void operator delete(void* memory) { CHECK(memory == g_object); strcat(g_log, "delete "); }
extern "C" void __cdecl Unused() { CHECK(false); }                                  // what only other functions of the file use
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CDRAINLIFEDEF_PASS22
#define FABLE_RETAIL_CTCDRAINLIFE_PASS22
#define FABLE_RETAIL_VT_CTCDRAINLIFE
#include "engine/CThingCreatureBase.h"
#include "engine/EHeroAbility.h"
#include "engine/CTCInventoryAbilities.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCDrainLife.h"
#include "engine/CDateAndTime.h"
template<> bool CDefinitionManager::GetDef<CSpecialAbilitiesDrainLifeDef>(long, CDefPointer<const CSpecialAbilitiesDrainLifeDef>*) const { CHECK(false); return false; }
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_Unused")
#pragma comment(linker, "/alternatename:??0CTCBase@@QAE@AAVCThing@@@Z=_Unused")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:?BulletTimeFrameUpdate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_Unused")
#pragma comment(linker, "/alternatename:?ConstructFromParams@CTCBase@@UAEXABVCTCParamsBase@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Copy@CTCBase@@UAEXABV1@@Z=_Unused")
#pragma comment(linker, "/alternatename:?DrawPreparePrimitivesForRendering@CTCBase@@UAEXABVCEnginePrimitivePrepareInfo@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?FrameUpdate@CTCDrainLife@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetAbilityLevel@CTCInventoryAbilities@@QBEJW4EHeroAbility@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetClassTypeName@CTCDrainLife@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetGlobalIndexFromClassIndex@CDefinitionManager@@QBEJABVCCharString@@J@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetInterfaceType@CTCDrainLife@@UBE?AW4ETCInterfaceType@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GlobalUpdate@CTCBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?HandleMessage@CTCBase@@UAEXABVCMessageBase@NTCMessages@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?HasFrameUpdate@CTCDrainLife@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?InitialActivate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsComponentSerialisable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsCopyable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsDriver@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsFreeForDeletion@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSerialisableForHeroState@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSerialiseCreatable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnCreate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnDie@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnInitialActivate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnKill@CTCDrainLife@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnLevelUnload@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnRemove@CTCDrainLife@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnSerialise@CTCBase@@MAEXAAVCPersistContext@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnSetInLimbo@CTCBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?RenderUpdate@CTCBase@@UAEXM@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Validate@CTCBase@@UBE_NAAVCCharString@@@Z=_Unused")
int main()
{
    for (unsigned int flags = 0; flags < 8; ++flags) {
        g_log[0] = 0; CHECK(Function(g_object, 0, flags) == g_object);
        CHECK(strcmp(g_log, (flags & 1) ? "destructor delete " : "destructor ") == 0);
    }
    printf(g_fails ? "007c3e70_TEST FAIL\n" : "CLandscapeBackgroundPatch_007c3e70_TEST PASS\n");
    return g_fails ? 1 : 0;
}

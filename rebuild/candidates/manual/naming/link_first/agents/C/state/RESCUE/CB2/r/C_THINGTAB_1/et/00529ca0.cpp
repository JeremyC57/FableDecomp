// Behaviour test for 0x00529CA0, the deleting destructor of CThingPhysicalSwitch. It is read from slot 0 of the class table in the row's object.
// The destructor 0x0083D6D0 and CThing::operator delete 0x004C73B0 are defined here and count their calls. Checked: the destructor runs once in
// every call, the delete only when bit 0 of the flags is set and with the same pointer, and the object's address comes back.
#include <cstdio>
#include <stdlib.h>
static int g_dtor_calls = 0;
static int g_del_calls = 0;
static void* g_destroyed = 0;
static void* g_last_deleted = 0;
extern "C" void __fastcall nf_dtor(void* self) { ++g_dtor_calls; g_destroyed = self; }
#pragma comment(linker, "/alternatename:??1CThingPhysicalSwitch@@UAE@XZ=@nf_dtor@4")
extern "C" void __fastcall nf_delete(void* p) { ++g_del_calls; g_last_deleted = p; }
#pragma comment(linker, "/alternatename:??3CThing@@KIXPAX@Z=@nf_delete@4")
extern "C" void* const nf_table[1];
#pragma comment(linker, "/alternatename:_nf_table=??_7CThingPhysicalSwitch@@6B@")
// The object also holds Alloc and the whole class table; none of their functions may run here.
extern "C" void __cdecl NF420TrapHit(const char* sym) { printf("VDD_PARITY_FAIL unexpected call %s\n", sym); exit(3); }
extern "C" void __cdecl NF420Trap0() { NF420TrapHit("??1CBaseIntelligentPointer@@UAE@XZ"); }
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=_NF420Trap0")
extern "C" void __cdecl NF420Trap1() { NF420TrapHit("??_G?$CIntelligentPointer@VCThing@@@@UAEPAXI@Z"); }
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThing@@@@UAEPAXI@Z=_NF420Trap1")
extern "C" void __cdecl NF420Trap2() { NF420TrapHit("??0CBaseIntelligentPointer@@QAE@XZ"); }
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=_NF420Trap2")
extern "C" void __cdecl NF420Trap3() { NF420TrapHit("?GetMaterialOnHitByMelee@CThingGameObject@@UBEJXZ"); }
#pragma comment(linker, "/alternatename:?GetMaterialOnHitByMelee@CThingGameObject@@UBEJXZ=_NF420Trap3")
extern "C" void __cdecl NF420Trap4() { NF420TrapHit("?ForceAnim@CThingGameObject@@UAEXABVCCharString@@_N@Z"); }
#pragma comment(linker, "/alternatename:?ForceAnim@CThingGameObject@@UAEXABVCCharString@@_N@Z=_NF420Trap4")
extern "C" void __cdecl NF420Trap5() { NF420TrapHit("?ForceAnim@CThingGameObject@@UAEXJ_N@Z"); }
#pragma comment(linker, "/alternatename:?ForceAnim@CThingGameObject@@UAEXJ_N@Z=_NF420Trap5")
extern "C" void __cdecl NF420Trap6() { NF420TrapHit("?IsIndestructible@CThingGameObject@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsIndestructible@CThingGameObject@@UBE_NXZ=_NF420Trap6")
extern "C" void __cdecl NF420Trap7() { NF420TrapHit("?IsGameObject@CThingGameObject@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsGameObject@CThingGameObject@@UBE_NXZ=_NF420Trap7")
extern "C" void __cdecl NF420Trap8() { NF420TrapHit("?OnHit@CThingGameObject@@UAEXAAVCHitParameters@@@Z"); }
#pragma comment(linker, "/alternatename:?OnHit@CThingGameObject@@UAEXAAVCHitParameters@@@Z=_NF420Trap8")
extern "C" void __cdecl NF420Trap9() { NF420TrapHit("?IsCover@CThingGameObject@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsCover@CThingGameObject@@UBE_NXZ=_NF420Trap9")
extern "C" void __cdecl NF420Trap10() { NF420TrapHit("?SetTriggerRadius@CThingGameObject@@UAEXM@Z"); }
#pragma comment(linker, "/alternatename:?SetTriggerRadius@CThingGameObject@@UAEXM@Z=_NF420Trap10")
extern "C" void __cdecl NF420Trap11() { NF420TrapHit("?GetTriggerRadius@CThingGameObject@@UBEMXZ"); }
#pragma comment(linker, "/alternatename:?GetTriggerRadius@CThingGameObject@@UBEMXZ=_NF420Trap11")
extern "C" void __cdecl NF420Trap12() { NF420TrapHit("?IsUsingTriggerRadius@CThingGameObject@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsUsingTriggerRadius@CThingGameObject@@UBE_NXZ=_NF420Trap12")
extern "C" void __cdecl NF420Trap13() { NF420TrapHit("?DrawIsTargeted@CThingGameObject@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?DrawIsTargeted@CThingGameObject@@UBE_NXZ=_NF420Trap13")
extern "C" void __cdecl NF420Trap14() { NF420TrapHit("?ModifyHealth@CThingPhysical@@UAEXM_N@Z"); }
#pragma comment(linker, "/alternatename:?ModifyHealth@CThingPhysical@@UAEXM_N@Z=_NF420Trap14")
extern "C" void __cdecl NF420Trap15() { NF420TrapHit("?PeekPMaterial@CThingPhysical@@UBE?AV?$CDefPointer@$$CBVCMaterialDef@@@@XZ"); }
#pragma comment(linker, "/alternatename:?PeekPMaterial@CThingPhysical@@UBE?AV?$CDefPointer@$$CBVCMaterialDef@@@@XZ=_NF420Trap15")
extern "C" void __cdecl NF420Trap16() { NF420TrapHit("?UseHighDetailQuadTree@CThingPhysical@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?UseHighDetailQuadTree@CThingPhysical@@UBE_NXZ=_NF420Trap16")
extern "C" void __cdecl NF420Trap17() { NF420TrapHit("?CanBlockUpperLevelNavigatingCreature@CThingPhysical@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?CanBlockUpperLevelNavigatingCreature@CThingPhysical@@UBE_NXZ=_NF420Trap17")
extern "C" void __cdecl NF420Trap18() { NF420TrapHit("?CanBlockNavigatingCreature@CThingPhysical@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?CanBlockNavigatingCreature@CThingPhysical@@UBE_NXZ=_NF420Trap18")
extern "C" void __cdecl NF420Trap19() { NF420TrapHit("?IsFragile@CThingPhysical@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsFragile@CThingPhysical@@UBE_NXZ=_NF420Trap19")
extern "C" void __cdecl NF420Trap20() { NF420TrapHit("?ClearTargetedByPlayer@CThingPhysical@@UAEXJ@Z"); }
#pragma comment(linker, "/alternatename:?ClearTargetedByPlayer@CThingPhysical@@UAEXJ@Z=_NF420Trap20")
extern "C" void __cdecl NF420Trap21() { NF420TrapHit("?SetTargetedByPlayer@CThingPhysical@@UAEXJ@Z"); }
#pragma comment(linker, "/alternatename:?SetTargetedByPlayer@CThingPhysical@@UAEXJ@Z=_NF420Trap21")
extern "C" void __cdecl NF420Trap22() { NF420TrapHit("?IsTargetedByPlayer@CThingPhysical@@UBE_NJ@Z"); }
#pragma comment(linker, "/alternatename:?IsTargetedByPlayer@CThingPhysical@@UBE_NJ@Z=_NF420Trap22")
extern "C" void __cdecl NF420Trap23() { NF420TrapHit("?IsHidden@CThingPhysical@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsHidden@CThingPhysical@@UBE_NXZ=_NF420Trap23")
extern "C" void __cdecl NF420Trap24() { NF420TrapHit("?IsCrop@CThingPhysical@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsCrop@CThingPhysical@@UBE_NXZ=_NF420Trap24")
extern "C" void __cdecl NF420Trap25() { NF420TrapHit("?GetProperties@CThingPhysical@@UBEKXZ"); }
#pragma comment(linker, "/alternatename:?GetProperties@CThingPhysical@@UBEKXZ=_NF420Trap25")
extern "C" void __cdecl NF420Trap26() { NF420TrapHit("?IsAffectedByDamage@CThingPhysical@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsAffectedByDamage@CThingPhysical@@UBE_NXZ=_NF420Trap26")
extern "C" void __cdecl NF420Trap27() { NF420TrapHit("?IsSolidToThing@CThingPhysical@@UBE_NPBV1@@Z"); }
#pragma comment(linker, "/alternatename:?IsSolidToThing@CThingPhysical@@UBE_NPBV1@@Z=_NF420Trap27")
extern "C" void __cdecl NF420Trap28() { NF420TrapHit("?SetPositionUsingBrain@CThing@@UAEXXZ"); }
#pragma comment(linker, "/alternatename:?SetPositionUsingBrain@CThing@@UAEXXZ=_NF420Trap28")
extern "C" void __cdecl NF420Trap29() { NF420TrapHit("?IsFrameUpdated@CThing@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsFrameUpdated@CThing@@UBE_NXZ=_NF420Trap29")
extern "C" void __cdecl NF420Trap30() { NF420TrapHit("?OnLevelUnload@CThing@@UAEXXZ"); }
#pragma comment(linker, "/alternatename:?OnLevelUnload@CThing@@UAEXXZ=_NF420Trap30")
extern "C" void __cdecl NF420Trap31() { NF420TrapHit("?OnNonKillingLevelUnload@CThing@@UAEXXZ"); }
#pragma comment(linker, "/alternatename:?OnNonKillingLevelUnload@CThing@@UAEXXZ=_NF420Trap31")
extern "C" void __cdecl NF420Trap32() { NF420TrapHit("?OnCollision@CThingGameObject@@UAEXW4ECollideType@@ABVC3DVector@@1PAVCThing@@@Z"); }
#pragma comment(linker, "/alternatename:?OnCollision@CThingGameObject@@UAEXW4ECollideType@@ABVC3DVector@@1PAVCThing@@@Z=_NF420Trap32")
extern "C" void __cdecl NF420Trap33() { NF420TrapHit("?GetFloorMaterial@CThing@@UBEJXZ"); }
#pragma comment(linker, "/alternatename:?GetFloorMaterial@CThing@@UBEJXZ=_NF420Trap33")
extern "C" void __cdecl NF420Trap34() { NF420TrapHit("?GetThingStandingOn@CThingGameObject@@UBEPBVCThing@@XZ"); }
#pragma comment(linker, "/alternatename:?GetThingStandingOn@CThingGameObject@@UBEPBVCThing@@XZ=_NF420Trap34")
extern "C" void __cdecl NF420Trap35() { NF420TrapHit("?GetThingStandingOn@CThingGameObject@@UAEPAVCThing@@XZ"); }
#pragma comment(linker, "/alternatename:?GetThingStandingOn@CThingGameObject@@UAEPAVCThing@@XZ=_NF420Trap35")
extern "C" void __cdecl NF420Trap36() { NF420TrapHit("?SetThingStandingOn@CThingGameObject@@UAEXPAVCThing@@@Z"); }
#pragma comment(linker, "/alternatename:?SetThingStandingOn@CThingGameObject@@UAEXPAVCThing@@@Z=_NF420Trap36")
extern "C" void __cdecl NF420Trap37() { NF420TrapHit("?DrawPreparePrimitivesForRendering@CThingPhysical@@UAE_NABVCEnginePrimitivePrepareInfo@@@Z"); }
#pragma comment(linker, "/alternatename:?DrawPreparePrimitivesForRendering@CThingPhysical@@UAE_NABVCEnginePrimitivePrepareInfo@@@Z=_NF420Trap37")
extern "C" void __cdecl NF420Trap38() { NF420TrapHit("?DrawGetPhysicsDebugInfo@CThingPhysical@@UBE_NAAVCThingPhysicalDebugInfo@@@Z"); }
#pragma comment(linker, "/alternatename:?DrawGetPhysicsDebugInfo@CThingPhysical@@UBE_NAAVCThingPhysicalDebugInfo@@@Z=_NF420Trap38")
extern "C" void __cdecl NF420Trap39() { NF420TrapHit("?DrawGetThingDisplayInformation@CThing@@UBE_NPAVCThingDrawInformation@@@Z"); }
#pragma comment(linker, "/alternatename:?DrawGetThingDisplayInformation@CThing@@UBE_NPAVCThingDrawInformation@@@Z=_NF420Trap39")
extern "C" void __cdecl NF420Trap40() { NF420TrapHit("?DrawIsDisplayingInformation@CThing@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?DrawIsDisplayingInformation@CThing@@UBE_NXZ=_NF420Trap40")
extern "C" void __cdecl NF420Trap41() { NF420TrapHit("?DrawIsShowingFacingDirection@CThing@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?DrawIsShowingFacingDirection@CThing@@UBE_NXZ=_NF420Trap41")
extern "C" void __cdecl NF420Trap42() { NF420TrapHit("?DrawGetPhysicsMesh@CThing@@UBEKXZ"); }
#pragma comment(linker, "/alternatename:?DrawGetPhysicsMesh@CThing@@UBEKXZ=_NF420Trap42")
extern "C" void __cdecl NF420Trap43() { NF420TrapHit("?DrawIsInDrawList@CThing@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?DrawIsInDrawList@CThing@@UBE_NXZ=_NF420Trap43")
extern "C" void __cdecl NF420Trap44() { NF420TrapHit("?DrawIsEditDrawable@CThing@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?DrawIsEditDrawable@CThing@@UBE_NXZ=_NF420Trap44")
extern "C" void __cdecl NF420Trap45() { NF420TrapHit("?SetAsDrawable@CThing@@UAEX_N@Z"); }
#pragma comment(linker, "/alternatename:?SetAsDrawable@CThing@@UAEX_N@Z=_NF420Trap45")
extern "C" void __cdecl NF420Trap46() { NF420TrapHit("?DrawIsDrawable@CThing@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?DrawIsDrawable@CThing@@UBE_NXZ=_NF420Trap46")
extern "C" void __cdecl NF420Trap47() { NF420TrapHit("?DrawUpdate@CThing@@UAEXPBVCInterpolationInfo@@@Z"); }
#pragma comment(linker, "/alternatename:?DrawUpdate@CThing@@UAEXPBVCInterpolationInfo@@@Z=_NF420Trap47")
extern "C" void __cdecl NF420Trap48() { NF420TrapHit("?DrawGetEditDrawInfo@CThingPhysical@@UBE_NMPAVCEditEngineDrawInfo@@@Z"); }
#pragma comment(linker, "/alternatename:?DrawGetEditDrawInfo@CThingPhysical@@UBE_NMPAVCEditEngineDrawInfo@@@Z=_NF420Trap48")
extern "C" void __cdecl NF420Trap49() { NF420TrapHit("?GetInfo@CThing@@UBEXPAVCThingInfo@@@Z"); }
#pragma comment(linker, "/alternatename:?GetInfo@CThing@@UBEXPAVCThingInfo@@@Z=_NF420Trap49")
extern "C" void __cdecl NF420Trap50() { NF420TrapHit("?GetChecksum@CThing@@UBEKXZ"); }
#pragma comment(linker, "/alternatename:?GetChecksum@CThing@@UBEKXZ=_NF420Trap50")
extern "C" void __cdecl NF420Trap51() { NF420TrapHit("?IsEntitySerialisable@CThing@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsEntitySerialisable@CThing@@UBE_NXZ=_NF420Trap51")
extern "C" void __cdecl NF420Trap52() { NF420TrapHit("?RenderUpdate@CThing@@UAE_NPBVCInterpolationInfo@@@Z"); }
#pragma comment(linker, "/alternatename:?RenderUpdate@CThing@@UAE_NPBVCInterpolationInfo@@@Z=_NF420Trap52")
extern "C" void __cdecl NF420Trap53() { NF420TrapHit("?WorldUpdateBulletTime@CThing@@UAEXXZ"); }
#pragma comment(linker, "/alternatename:?WorldUpdateBulletTime@CThing@@UAEXXZ=_NF420Trap53")
extern "C" void __cdecl NF420Trap54() { NF420TrapHit("?WorldUpdate@CThingGameObject@@UAE_NXZ"); }
#pragma comment(linker, "/alternatename:?WorldUpdate@CThingGameObject@@UAE_NXZ=_NF420Trap54")
extern "C" void __cdecl NF420Trap55() { NF420TrapHit("?ValidateThing@CThing@@UBE_NAAVCCharString@@@Z"); }
#pragma comment(linker, "/alternatename:?ValidateThing@CThing@@UBE_NAAVCCharString@@@Z=_NF420Trap55")
extern "C" void __cdecl NF420Trap56() { NF420TrapHit("?IsToBePlacedInMap@CThing@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsToBePlacedInMap@CThing@@UBE_NXZ=_NF420Trap56")
extern "C" void __cdecl NF420Trap57() { NF420TrapHit("?ConstructFromBinarySave@CThing@@UAEXAAVCMemoryDataInputStream@@ABVCSerialiseInfo@1@@Z"); }
#pragma comment(linker, "/alternatename:?ConstructFromBinarySave@CThing@@UAEXAAVCMemoryDataInputStream@@ABVCSerialiseInfo@1@@Z=_NF420Trap57")
extern "C" void __cdecl NF420Trap58() { NF420TrapHit("?CreateFromDef@CThing@@MAEXABVCThingBaseDef@@@Z"); }
#pragma comment(linker, "/alternatename:?CreateFromDef@CThing@@MAEXABVCThingBaseDef@@@Z=_NF420Trap58")
extern "C" void __cdecl NF420Trap59() { NF420TrapHit("?OnSetInLimbo@CThing@@MAEX_N@Z"); }
#pragma comment(linker, "/alternatename:?OnSetInLimbo@CThing@@MAEX_N@Z=_NF420Trap59")
extern "C" void __cdecl NF420Trap60() { NF420TrapHit("?PreOnKill@CThing@@MAE_NXZ"); }
#pragma comment(linker, "/alternatename:?PreOnKill@CThing@@MAE_NXZ=_NF420Trap60")
extern "C" void __cdecl NF420Trap61() { NF420TrapHit("?OnKill@CThing@@MAEXXZ"); }
#pragma comment(linker, "/alternatename:?OnKill@CThing@@MAEXXZ=_NF420Trap61")
extern "C" void __cdecl NF420Trap62() { NF420TrapHit("?OnDie@CThingPhysical@@MAEXXZ"); }
#pragma comment(linker, "/alternatename:?OnDie@CThingPhysical@@MAEXXZ=_NF420Trap62")
extern "C" void __cdecl NF420Trap63() { NF420TrapHit("?OnInitialActivate@CThing@@UAEXXZ"); }
#pragma comment(linker, "/alternatename:?OnInitialActivate@CThing@@UAEXXZ=_NF420Trap63")
extern "C" void __cdecl NF420Trap64() { NF420TrapHit("?InitialActivate@CThingGameObject@@MAEXXZ"); }
#pragma comment(linker, "/alternatename:?InitialActivate@CThingGameObject@@MAEXXZ=_NF420Trap64")
extern "C" void __cdecl NF420Trap65() { NF420TrapHit("?OnCreate@CThingGameObject@@MAE_NXZ"); }
#pragma comment(linker, "/alternatename:?OnCreate@CThingGameObject@@MAE_NXZ=_NF420Trap65")
extern "C" void __cdecl NF420Trap66() { NF420TrapHit("?CopyGameState@CThingGameObject@@UAEXABVCThing@@@Z"); }
#pragma comment(linker, "/alternatename:?CopyGameState@CThingGameObject@@UAEXABVCThing@@@Z=_NF420Trap66")
extern "C" void __cdecl NF420Trap67() { NF420TrapHit("?ConstructFromGameStateScript@CThing@@UAE_NPBD@Z"); }
#pragma comment(linker, "/alternatename:?ConstructFromGameStateScript@CThing@@UAE_NPBD@Z=_NF420Trap67")
extern "C" void __cdecl NF420Trap68() { NF420TrapHit("?ConstructAlreadyExistingThingFromLevelScript@CThing@@UAE_NPBD@Z"); }
#pragma comment(linker, "/alternatename:?ConstructAlreadyExistingThingFromLevelScript@CThing@@UAE_NPBD@Z=_NF420Trap68")
extern "C" void __cdecl NF420Trap69() { NF420TrapHit("?ConstructFromLevelScript@CThingGameObject@@UAE_NPBD@Z"); }
#pragma comment(linker, "/alternatename:?ConstructFromLevelScript@CThingGameObject@@UAE_NPBD@Z=_NF420Trap69")
extern "C" void __cdecl NF420Trap70() { NF420TrapHit("?SerialiseGameState@CThingPhysical@@UAE_NAAVCPersistContext@@@Z"); }
#pragma comment(linker, "/alternatename:?SerialiseGameState@CThingPhysical@@UAE_NAAVCPersistContext@@@Z=_NF420Trap70")
extern "C" void __cdecl NF420Trap71() { NF420TrapHit("?Save@CThingPhysical@@MAEXAAVCCharString@@@Z"); }
#pragma comment(linker, "/alternatename:?Save@CThingPhysical@@MAEXAAVCCharString@@@Z=_NF420Trap71")
extern "C" void __cdecl NF420Trap72() { NF420TrapHit("?Validate@CBaseObject@@UBEXXZ"); }
#pragma comment(linker, "/alternatename:?Validate@CBaseObject@@UBEXXZ=_NF420Trap72")
extern "C" void __cdecl NF420Trap73() { NF420TrapHit("??_GCThingGameObject@@UAEPAXI@Z"); }
#pragma comment(linker, "/alternatename:??_GCThingGameObject@@UAEPAXI@Z=_NF420Trap73")
extern "C" void __cdecl NF420Trap74() { NF420TrapHit("??0CThingPhysical@@QAE@K@Z"); }
#pragma comment(linker, "/alternatename:??0CThingPhysical@@QAE@K@Z=_NF420Trap74")
extern "C" void __cdecl NF420Trap75() { NF420TrapHit("??1CThingGameObject@@UAE@XZ"); }
#pragma comment(linker, "/alternatename:??1CThingGameObject@@UAE@XZ=_NF420Trap75")
extern "C" void __cdecl NF420Trap76() { NF420TrapHit("?DrawPreparePrimitivesForRendering@CThingPhysicalSwitch@@UAE_NABVCEnginePrimitivePrepareInfo@@@Z"); }
#pragma comment(linker, "/alternatename:?DrawPreparePrimitivesForRendering@CThingPhysicalSwitch@@UAE_NABVCEnginePrimitivePrepareInfo@@@Z=_NF420Trap76")
extern "C" void __cdecl NF420Trap77() { NF420TrapHit("?DrawGetEditDrawInfo@CThingPhysicalSwitch@@UBE_NMPAVCEditEngineDrawInfo@@@Z"); }
#pragma comment(linker, "/alternatename:?DrawGetEditDrawInfo@CThingPhysicalSwitch@@UBE_NMPAVCEditEngineDrawInfo@@@Z=_NF420Trap77")
extern "C" void __cdecl NF420Trap78() { NF420TrapHit("?IsEntitySerialisable@CThingPhysicalSwitch@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsEntitySerialisable@CThingPhysicalSwitch@@UBE_NXZ=_NF420Trap78")
extern "C" void __cdecl NF420Trap79() { NF420TrapHit("?WorldUpdate@CThingPhysicalSwitch@@UAE_NXZ"); }
#pragma comment(linker, "/alternatename:?WorldUpdate@CThingPhysicalSwitch@@UAE_NXZ=_NF420Trap79")
extern "C" void __cdecl NF420Trap80() { NF420TrapHit("?OnCreate@CThingPhysicalSwitch@@MAE_NXZ"); }
#pragma comment(linker, "/alternatename:?OnCreate@CThingPhysicalSwitch@@MAE_NXZ=_NF420Trap80")
extern "C" void __cdecl NF420Trap81() { NF420TrapHit("?ConstructFromLevelScript@CThingPhysicalSwitch@@UAE_NPBD@Z"); }
#pragma comment(linker, "/alternatename:?ConstructFromLevelScript@CThingPhysicalSwitch@@UAE_NPBD@Z=_NF420Trap81")
extern "C" void __cdecl NF420Trap82() { NF420TrapHit("?SerialiseGameState@CThingPhysicalSwitch@@UAE_NAAVCPersistContext@@@Z"); }
#pragma comment(linker, "/alternatename:?SerialiseGameState@CThingPhysicalSwitch@@UAE_NAAVCPersistContext@@@Z=_NF420Trap82")
extern "C" void __cdecl NF420Trap83() { NF420TrapHit("?Save@CThingPhysicalSwitch@@UAEXAAVCCharString@@@Z"); }
#pragma comment(linker, "/alternatename:?Save@CThingPhysicalSwitch@@UAEXAAVCCharString@@@Z=_NF420Trap83")
extern "C" void __cdecl NF420Trap84() { NF420TrapHit("??_GCThingPhysicalSwitch@@UAEPAXI@Z"); }
#pragma comment(linker, "/alternatename:??_GCThingPhysicalSwitch@@UAEPAXI@Z=_NF420Trap84")
extern "C" void __cdecl NF420Trap85() { NF420TrapHit("??0CCharString@@QAE@XZ"); }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=_NF420Trap85")
extern "C" void __cdecl NF420Trap86() { NF420TrapHit("??2CThing@@KIPAXI_N@Z"); }
#pragma comment(linker, "/alternatename:??2CThing@@KIPAXI_N@Z=_NF420Trap86")

typedef void* (__fastcall* DeletingDestructor)(void* self, int edx_unused, unsigned int flags);

int main() {
    static long object[0xd8 / 4];
    DeletingDestructor destroy = (DeletingDestructor)nf_table[0];
    bool ok = true;
    for (unsigned int flags = 0; flags < 4; ++flags) {
        g_dtor_calls = g_del_calls = 0;
        g_destroyed = g_last_deleted = 0;
        void* r = destroy(object, 0, flags);
        bool freed = (flags & 1) != 0;
        ok = ok && r == object && g_dtor_calls == 1 && g_destroyed == object;
        ok = ok && g_del_calls == (freed ? 1 : 0) && g_last_deleted == (freed ? (void*)object : 0);
    }
    printf(ok ? "VDD_PARITY_OK\n" : "VDD_PARITY_FAIL\n");
    return ok ? 0 : 1;
}

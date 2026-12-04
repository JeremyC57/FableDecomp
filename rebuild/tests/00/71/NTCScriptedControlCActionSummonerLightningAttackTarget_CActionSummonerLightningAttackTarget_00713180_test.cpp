#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
// Widths and field offsets are checked against the shared engine declarations.
template<class T> static T ReadField(const void* p,unsigned offset) { T x; memcpy(&x,static_cast<const unsigned char*>(p)+offset,sizeof(T));return x; }

#define FABLE_RETAIL_SCRIPTEDTHING_ACTION_OWNERS
#define FABLE_RETAIL_CACTIONSUMMONERLIGHTNINGATTACKTARGET_PTARGET
#define FABLE_RETAIL_CACTIONMOVETO_CONSTRUCTORS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE_INLINE_CTOR
#define FABLE_RETAIL_CACTIONMOVETO_ONACTIVATE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/NTCScriptedControl_CActionMoveTo.h"
#include "engine/NTCScriptedControl_CActionSummonerLightningAttackTarget.h"
#undef private
#undef protected
extern "C" NTCScriptedControl::CActionSummonerLightningAttackTarget* __fastcall CallSelected(NTCScriptedControl::CActionSummonerLightningAttackTarget*, void*, const CThing&);
#pragma comment(linker, "/alternatename:@CallSelected@12=??0CActionSummonerLightningAttackTarget@NTCScriptedControl@@QAE@ABVCThing@@@Z")


static int baseCalls;
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() { ++baseCalls; }
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
static bool cleanBase(const CTCScriptedControl::CActionBase& a) { return !ReadField<void*>(&a,4) && !ReadField<unsigned char>(&a,8) && !ReadField<unsigned char>(&a,9); }

CScriptThing::CScriptThing() : CBaseClass() {}
static const CThing* expectedThing;
static int handles,positions;
static C3DVector coordinates;
C3DVector const& CThing::GetPos() const {if(this!=expectedThing)abort(); ++positions;return coordinates;}
CScriptThing CThing::GetScriptThing() const { if(this!=expectedThing)abort();++handles;return CScriptThing(); }

typedef NTCScriptedControl::CActionSummonerLightningAttackTarget Action;
int main(){for(int i=0;i<6;++i){union{double align;unsigned char b[sizeof(CThing)];} receiver;expectedThing=reinterpret_cast<CThing*>(receiver.b);coordinates.X=float(i);coordinates.Y=-float(i+1);coordinates.Z=float(i+3);union{double align;unsigned char b[sizeof(Action)];} slot;memset(slot.b,0xcb,sizeof slot.b);Action* a=reinterpret_cast<Action*>(slot.b);if(CallSelected(a,0,*reinterpret_cast<CThing*>(receiver.b))!=a || !cleanBase(*a) || handles!=i+1)return 1;if(ReadField<unsigned char>(a,24) || ReadField<unsigned char>(a,25) || ReadField<float>(a,40)!=coordinates.X || ReadField<float>(a,44)!=coordinates.Y || ReadField<float>(a,48)!=coordinates.Z || ReadField<float>(a,52)!=0.013888889f || positions!=i+1 || baseCalls!=2*(i+1))return 2;}puts("00713180_TEST PASS");return 0;}
// Uncalled sibling service and virtual-table boundaries in this production object.
extern "C" void __cdecl UnusedActionBoundary0(){ printf("Unexpected ??0CBaseClassNonCopyable@@IAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??0CBaseClassNonCopyable@@IAE@XZ=_UnusedActionBoundary0")
extern "C" void __cdecl UnusedActionBoundary1(){ printf("Unexpected ??1CActionBase@CTCScriptedControl@@UAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??1CActionBase@CTCScriptedControl@@UAE@XZ=_UnusedActionBoundary1")
extern "C" void __cdecl UnusedActionBoundary2(){ printf("Unexpected ??1CActionTurnToFacePosition@NTCScriptedControl@@UAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??1CActionTurnToFacePosition@NTCScriptedControl@@UAE@XZ=_UnusedActionBoundary2")
extern "C" void __cdecl UnusedActionBoundary3(){ printf("Unexpected ??1CBaseClass@@UAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??1CBaseClass@@UAE@XZ=_UnusedActionBoundary3")
extern "C" void __cdecl UnusedActionBoundary4(){ printf("Unexpected ??_GCActionSummonerLightningAttackTarget@NTCScriptedControl@@UAEPAXI@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??_GCActionSummonerLightningAttackTarget@NTCScriptedControl@@UAEPAXI@Z=_UnusedActionBoundary4")
extern "C" void __cdecl UnusedActionBoundary5(){ printf("Unexpected ??_GCActionTurnToFacePosition@NTCScriptedControl@@UAEPAXI@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??_GCActionTurnToFacePosition@NTCScriptedControl@@UAEPAXI@Z=_UnusedActionBoundary5")
extern "C" void __cdecl UnusedActionBoundary6(){ printf("Unexpected ??_GCScriptThing@@UAEPAXI@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??_GCScriptThing@@UAEPAXI@Z=_UnusedActionBoundary6")
extern "C" void __cdecl UnusedActionBoundary7(){ printf("Unexpected ?DecrementScriptCounter@CScriptThing@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?DecrementScriptCounter@CScriptThing@@UAEXXZ=_UnusedActionBoundary7")
extern "C" void __cdecl UnusedActionBoundary8(){ printf("Unexpected ?GetActionName@CActionSummonerLightningAttackTarget@NTCScriptedControl@@UBE?AVCCharString@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetActionName@CActionSummonerLightningAttackTarget@NTCScriptedControl@@UBE?AVCCharString@@XZ=_UnusedActionBoundary8")
extern "C" void __cdecl UnusedActionBoundary9(){ printf("Unexpected ?GetActionName@CActionTurnToFacePosition@NTCScriptedControl@@UBE?AVCCharString@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetActionName@CActionTurnToFacePosition@NTCScriptedControl@@UBE?AVCCharString@@XZ=_UnusedActionBoundary9")
extern "C" void __cdecl UnusedActionBoundary10(){ printf("Unexpected ?GetActivationTriggerStatus@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetActivationTriggerStatus@CScriptThing@@UBE_NXZ=_UnusedActionBoundary10")
extern "C" void __cdecl UnusedActionBoundary11(){ printf("Unexpected ?GetAngleXY@CScriptThing@@UBEMXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetAngleXY@CScriptThing@@UBEMXZ=_UnusedActionBoundary11")
extern "C" void __cdecl UnusedActionBoundary12(){ printf("Unexpected ?GetCurrentMapName@CScriptThing@@UBE?AVCCharString@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetCurrentMapName@CScriptThing@@UBE?AVCCharString@@XZ=_UnusedActionBoundary12")
extern "C" void __cdecl UnusedActionBoundary13(){ printf("Unexpected ?GetCurrentScriptPriority@CScriptThing@@UBE?AW4EScriptAIPriority@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetCurrentScriptPriority@CScriptThing@@UBE?AW4EScriptAIPriority@@XZ=_UnusedActionBoundary13")
extern "C" void __cdecl UnusedActionBoundary14(){ printf("Unexpected ?GetCurrentStateGroupType@CScriptThing@@UBE?AW4EAIStateGroupType@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetCurrentStateGroupType@CScriptThing@@UBE?AW4EAIStateGroupType@@XZ=_UnusedActionBoundary14")
extern "C" void __cdecl UnusedActionBoundary15(){ printf("Unexpected ?GetDataString@CScriptThing@@UBE?AVCCharString@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetDataString@CScriptThing@@UBE?AVCCharString@@XZ=_UnusedActionBoundary15")
extern "C" void __cdecl UnusedActionBoundary16(){ printf("Unexpected ?GetDefName@CScriptThing@@UBE?AVCCharString@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetDefName@CScriptThing@@UBE?AVCCharString@@XZ=_UnusedActionBoundary16")
extern "C" void __cdecl UnusedActionBoundary17(){ printf("Unexpected ?GetFocalPos@CScriptThing@@UBE?AVC3DVector@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetFocalPos@CScriptThing@@UBE?AVC3DVector@@XZ=_UnusedActionBoundary17")
extern "C" void __cdecl UnusedActionBoundary18(){ printf("Unexpected ?GetHomeMapName@CScriptThing@@UBE?AVCCharString@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetHomeMapName@CScriptThing@@UBE?AVCCharString@@XZ=_UnusedActionBoundary18")
extern "C" void __cdecl UnusedActionBoundary19(){ printf("Unexpected ?GetHomePos@CScriptThing@@UBE?AVC3DVector@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetHomePos@CScriptThing@@UBE?AVC3DVector@@XZ=_UnusedActionBoundary19")
extern "C" void __cdecl UnusedActionBoundary20(){ printf("Unexpected ?GetName@CScriptThing@@UBEABVCCharString@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetName@CScriptThing@@UBEABVCCharString@@XZ=_UnusedActionBoundary20")
extern "C" void __cdecl UnusedActionBoundary21(){ printf("Unexpected ?GetPThing@CScriptThing@@UBEPAVCThing@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetPThing@CScriptThing@@UBEPAVCThing@@XZ=_UnusedActionBoundary21")
extern "C" void __cdecl UnusedActionBoundary22(){ printf("Unexpected ?GetPThingUniqueID@CScriptThing@@UBE_KXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetPThingUniqueID@CScriptThing@@UBE_KXZ=_UnusedActionBoundary22")
extern "C" void __cdecl UnusedActionBoundary23(){ printf("Unexpected ?GetPos@CScriptThing@@UBEABVC3DVector@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetPos@CScriptThing@@UBEABVC3DVector@@XZ=_UnusedActionBoundary23")
extern "C" void __cdecl UnusedActionBoundary24(){ printf("Unexpected ?GetPos@CThing@@QBEABVC3DVector@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=_UnusedActionBoundary24")
extern "C" void __cdecl UnusedActionBoundary25(){ printf("Unexpected ?GetScriptCounter@CScriptThing@@UAEJXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetScriptCounter@CScriptThing@@UAEJXZ=_UnusedActionBoundary25")
extern "C" void __cdecl UnusedActionBoundary26(){ printf("Unexpected ?GetScriptThing@CThing@@QBE?AVCScriptThing@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetScriptThing@CThing@@QBE?AVCScriptThing@@XZ=_UnusedActionBoundary26")
extern "C" void __cdecl UnusedActionBoundary27(){ printf("Unexpected ?IncrementScriptCounter@CScriptThing@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IncrementScriptCounter@CScriptThing@@UAEXXZ=_UnusedActionBoundary27")
extern "C" void __cdecl UnusedActionBoundary28(){ printf("Unexpected ?IsAlive@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsAlive@CScriptThing@@UBE_NXZ=_UnusedActionBoundary28")
extern "C" void __cdecl UnusedActionBoundary29(){ printf("Unexpected ?IsAwareOfHero@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsAwareOfHero@CScriptThing@@UBE_NXZ=_UnusedActionBoundary29")
extern "C" void __cdecl UnusedActionBoundary30(){ printf("Unexpected ?IsBeingCarriedBy@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsBeingCarriedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary30")
extern "C" void __cdecl UnusedActionBoundary31(){ printf("Unexpected ?IsDead@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsDead@CScriptThing@@UBE_NXZ=_UnusedActionBoundary31")
extern "C" void __cdecl UnusedActionBoundary32(){ printf("Unexpected ?IsEqualTo@CScriptThing@@MBE_NABV1@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsEqualTo@CScriptThing@@MBE_NABV1@@Z=_UnusedActionBoundary32")
extern "C" void __cdecl UnusedActionBoundary33(){ printf("Unexpected ?IsNull@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsNull@CScriptThing@@UBE_NXZ=_UnusedActionBoundary33")
extern "C" void __cdecl UnusedActionBoundary34(){ printf("Unexpected ?IsOpenDoor@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsOpenDoor@CScriptThing@@UBE_NXZ=_UnusedActionBoundary34")
extern "C" void __cdecl UnusedActionBoundary35(){ printf("Unexpected ?IsSneaking@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsSneaking@CScriptThing@@UBE_NXZ=_UnusedActionBoundary35")
extern "C" void __cdecl UnusedActionBoundary36(){ printf("Unexpected ?IsSummonedCreature@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsSummonedCreature@CScriptThing@@UBE_NXZ=_UnusedActionBoundary36")
extern "C" void __cdecl UnusedActionBoundary37(){ printf("Unexpected ?IsUnconscious@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsUnconscious@CScriptThing@@UBE_NXZ=_UnusedActionBoundary37")
extern "C" void __cdecl UnusedActionBoundary38(){ printf("Unexpected ?IsUsable@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsUsable@CScriptThing@@UBE_NXZ=_UnusedActionBoundary38")
extern "C" void __cdecl UnusedActionBoundary39(){ printf("Unexpected ?MsgAttackedWithBareHandsWithoutHittingAnything@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgAttackedWithBareHandsWithoutHittingAnything@CScriptThing@@UBE_NXZ=_UnusedActionBoundary39")
extern "C" void __cdecl UnusedActionBoundary40(){ printf("Unexpected ?MsgAttackedWithMeleeWeaponWithoutHittingAnything@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgAttackedWithMeleeWeaponWithoutHittingAnything@CScriptThing@@UBE_NXZ=_UnusedActionBoundary40")
extern "C" void __cdecl UnusedActionBoundary41(){ printf("Unexpected ?MsgExpressionPerformedTo@CScriptThing@@UBE_NAAVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgExpressionPerformedTo@CScriptThing@@UBE_NAAVCCharString@@@Z=_UnusedActionBoundary41")
extern "C" void __cdecl UnusedActionBoundary42(){ printf("Unexpected ?MsgGetThingsKilled@CScriptThing@@UBE_NAAV?$vector@KV?$allocator@K@std@@@std@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgGetThingsKilled@CScriptThing@@UBE_NAAV?$vector@KV?$allocator@K@std@@@std@@@Z=_UnusedActionBoundary42")
extern "C" void __cdecl UnusedActionBoundary43(){ printf("Unexpected ?MsgHitEnemyWithBareHands@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgHitEnemyWithBareHands@CScriptThing@@UBE_NXZ=_UnusedActionBoundary43")
extern "C" void __cdecl UnusedActionBoundary44(){ printf("Unexpected ?MsgHitEnemyWithMeleeWeapon@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgHitEnemyWithMeleeWeapon@CScriptThing@@UBE_NXZ=_UnusedActionBoundary44")
extern "C" void __cdecl UnusedActionBoundary45(){ printf("Unexpected ?MsgHitEnemyWithRangedWeapon@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgHitEnemyWithRangedWeapon@CScriptThing@@UBE_NXZ=_UnusedActionBoundary45")
extern "C" void __cdecl UnusedActionBoundary46(){ printf("Unexpected ?MsgHitFriendWithBareHands@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgHitFriendWithBareHands@CScriptThing@@UBE_NXZ=_UnusedActionBoundary46")
extern "C" void __cdecl UnusedActionBoundary47(){ printf("Unexpected ?MsgHitFriendWithMeleeWeapon@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgHitFriendWithMeleeWeapon@CScriptThing@@UBE_NXZ=_UnusedActionBoundary47")
extern "C" void __cdecl UnusedActionBoundary48(){ printf("Unexpected ?MsgHitFriendWithRangedWeapon@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgHitFriendWithRangedWeapon@CScriptThing@@UBE_NXZ=_UnusedActionBoundary48")
extern "C" void __cdecl UnusedActionBoundary49(){ printf("Unexpected ?MsgHowLongWasExpressionPerformed@CScriptThing@@UBEJXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgHowLongWasExpressionPerformed@CScriptThing@@UBEJXZ=_UnusedActionBoundary49")
extern "C" void __cdecl UnusedActionBoundary50(){ printf("Unexpected ?MsgIsHitBy@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsHitBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary50")
extern "C" void __cdecl UnusedActionBoundary51(){ printf("Unexpected ?MsgIsHitByAnyAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsHitByAnyAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary51")
extern "C" void __cdecl UnusedActionBoundary52(){ printf("Unexpected ?MsgIsHitByAnyNonAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsHitByAnyNonAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary52")
extern "C" void __cdecl UnusedActionBoundary53(){ printf("Unexpected ?MsgIsHitByAnySpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsHitByAnySpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary53")
extern "C" void __cdecl UnusedActionBoundary54(){ printf("Unexpected ?MsgIsHitBySpecialAbilityFrom@CScriptThing@@UBE_NW4EHeroAbility@@ABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsHitBySpecialAbilityFrom@CScriptThing@@UBE_NW4EHeroAbility@@ABVCCharString@@@Z=_UnusedActionBoundary54")
extern "C" void __cdecl UnusedActionBoundary55(){ printf("Unexpected ?MsgIsHitByWithDecapitate@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsHitByWithDecapitate@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary55")
extern "C" void __cdecl UnusedActionBoundary56(){ printf("Unexpected ?MsgIsHitByWithFlourish@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsHitByWithFlourish@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary56")
extern "C" void __cdecl UnusedActionBoundary57(){ printf("Unexpected ?MsgIsHitByWithProjectileWeapon@CScriptThing@@UBE_NABVCCharString@@AAM@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsHitByWithProjectileWeapon@CScriptThing@@UBE_NABVCCharString@@AAM@Z=_UnusedActionBoundary57")
extern "C" void __cdecl UnusedActionBoundary58(){ printf("Unexpected ?MsgIsHitByWithWeapon@CScriptThing@@UBE_NABVCCharString@@0@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsHitByWithWeapon@CScriptThing@@UBE_NABVCCharString@@0@Z=_UnusedActionBoundary58")
extern "C" void __cdecl UnusedActionBoundary59(){ printf("Unexpected ?MsgIsKicked@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsKicked@CScriptThing@@UBE_NXZ=_UnusedActionBoundary59")
extern "C" void __cdecl UnusedActionBoundary60(){ printf("Unexpected ?MsgIsKilledBy@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsKilledBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary60")
extern "C" void __cdecl UnusedActionBoundary61(){ printf("Unexpected ?MsgIsKnockedOutBy@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsKnockedOutBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary61")
extern "C" void __cdecl UnusedActionBoundary62(){ printf("Unexpected ?MsgIsPresentedWithItem@CScriptThing@@UBE_NAAVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsPresentedWithItem@CScriptThing@@UBE_NAAVCCharString@@@Z=_UnusedActionBoundary62")
extern "C" void __cdecl UnusedActionBoundary63(){ printf("Unexpected ?MsgIsTalkedToBy@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsTalkedToBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary63")
extern "C" void __cdecl UnusedActionBoundary64(){ printf("Unexpected ?MsgIsTriggeredBy@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsTriggeredBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary64")
extern "C" void __cdecl UnusedActionBoundary65(){ printf("Unexpected ?MsgIsUsedBy@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsUsedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary65")
extern "C" void __cdecl UnusedActionBoundary66(){ printf("Unexpected ?MsgOnCutSceneAnimEvent@CScriptThing@@UBE_NAAVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgOnCutSceneAnimEvent@CScriptThing@@UBE_NAAVCCharString@@@Z=_UnusedActionBoundary66")
extern "C" void __cdecl UnusedActionBoundary67(){ printf("Unexpected ?MsgOnMoralityChanged@CScriptThing@@UBE_NAAJ@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgOnMoralityChanged@CScriptThing@@UBE_NAAJ@Z=_UnusedActionBoundary67")
extern "C" void __cdecl UnusedActionBoundary68(){ printf("Unexpected ?MsgOpenedChest@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgOpenedChest@CScriptThing@@UBE_NXZ=_UnusedActionBoundary68")
extern "C" void __cdecl UnusedActionBoundary69(){ printf("Unexpected ?MsgPerformedAnyAggressiveSpecialAbility@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgPerformedAnyAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_UnusedActionBoundary69")
extern "C" void __cdecl UnusedActionBoundary70(){ printf("Unexpected ?MsgPerformedAnyNonAggressiveSpecialAbility@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgPerformedAnyNonAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_UnusedActionBoundary70")
extern "C" void __cdecl UnusedActionBoundary71(){ printf("Unexpected ?MsgPerformedAnySpecialAbility@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgPerformedAnySpecialAbility@CScriptThing@@UBE_NXZ=_UnusedActionBoundary71")
extern "C" void __cdecl UnusedActionBoundary72(){ printf("Unexpected ?MsgPerformedFlourish@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgPerformedFlourish@CScriptThing@@UBE_NXZ=_UnusedActionBoundary72")
extern "C" void __cdecl UnusedActionBoundary73(){ printf("Unexpected ?MsgPerformedSpecialAbility@CScriptThing@@UBE_NW4EHeroAbility@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgPerformedSpecialAbility@CScriptThing@@UBE_NW4EHeroAbility@@@Z=_UnusedActionBoundary73")
extern "C" void __cdecl UnusedActionBoundary74(){ printf("Unexpected ?MsgPerformedSuccessfulFlourish@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgPerformedSuccessfulFlourish@CScriptThing@@UBE_NXZ=_UnusedActionBoundary74")
extern "C" void __cdecl UnusedActionBoundary75(){ printf("Unexpected ?MsgReceivedInventoryItem@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgReceivedInventoryItem@CScriptThing@@UBE_NXZ=_UnusedActionBoundary75")
extern "C" void __cdecl UnusedActionBoundary76(){ printf("Unexpected ?MsgReceivedMoney@CScriptThing@@UBE_NAAJ@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgReceivedMoney@CScriptThing@@UBE_NAAJ@Z=_UnusedActionBoundary76")
extern "C" void __cdecl UnusedActionBoundary77(){ printf("Unexpected ?MsgTalkedToAnyone@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgTalkedToAnyone@CScriptThing@@UBE_NXZ=_UnusedActionBoundary77")
extern "C" void __cdecl UnusedActionBoundary78(){ printf("Unexpected ?MsgWhoExpressedToMe@CScriptThing@@UBE?AV1@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgWhoExpressedToMe@CScriptThing@@UBE?AV1@XZ=_UnusedActionBoundary78")
extern "C" void __cdecl UnusedActionBoundary79(){ printf("Unexpected ?MsgWhoHitMe@CScriptThing@@UBE?AV1@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgWhoHitMe@CScriptThing@@UBE?AV1@XZ=_UnusedActionBoundary79")
extern "C" void __cdecl UnusedActionBoundary80(){ printf("Unexpected ?MsgWhoKilledMe@CScriptThing@@UBE?AV1@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgWhoKilledMe@CScriptThing@@UBE?AV1@XZ=_UnusedActionBoundary80")
extern "C" void __cdecl UnusedActionBoundary81(){ printf("Unexpected ?MsgWhoKnockedMeOut@CScriptThing@@UBE?AV1@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgWhoKnockedMeOut@CScriptThing@@UBE?AV1@XZ=_UnusedActionBoundary81")
extern "C" void __cdecl UnusedActionBoundary82(){ printf("Unexpected ?MsgWhoTalkedToMe@CScriptThing@@UBE?AV1@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgWhoTalkedToMe@CScriptThing@@UBE?AV1@XZ=_UnusedActionBoundary82")
extern "C" void __cdecl UnusedActionBoundary83(){ printf("Unexpected ?OnActivate@CActionSummonerLightningAttackTarget@NTCScriptedControl@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?OnActivate@CActionSummonerLightningAttackTarget@NTCScriptedControl@@UAEXXZ=_UnusedActionBoundary83")
extern "C" void __cdecl UnusedActionBoundary84(){ printf("Unexpected ?OnAdd@CActionBase@CTCScriptedControl@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?OnAdd@CActionBase@CTCScriptedControl@@UAEXXZ=_UnusedActionBoundary84")
extern "C" void __cdecl UnusedActionBoundary85(){ printf("Unexpected ?OnAdd@CActionSummonerLightningAttackTarget@NTCScriptedControl@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?OnAdd@CActionSummonerLightningAttackTarget@NTCScriptedControl@@UAEXXZ=_UnusedActionBoundary85")
extern "C" void __cdecl UnusedActionBoundary86(){ printf("Unexpected ?OnCleanup@CActionBase@CTCScriptedControl@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?OnCleanup@CActionBase@CTCScriptedControl@@UAEXXZ=_UnusedActionBoundary86")
extern "C" void __cdecl UnusedActionBoundary87(){ printf("Unexpected ?SetActivationTriggerStatus@CScriptThing@@UAEX_N@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?SetActivationTriggerStatus@CScriptThing@@UAEX_N@Z=_UnusedActionBoundary87")
extern "C" void __cdecl UnusedActionBoundary88(){ printf("Unexpected ?SetAsUsable@CScriptThing@@UAEX_N@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?SetAsUsable@CScriptThing@@UAEX_N@Z=_UnusedActionBoundary88")
extern "C" void __cdecl UnusedActionBoundary89(){ printf("Unexpected ?SetDataString@CScriptThing@@UAEXABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?SetDataString@CScriptThing@@UAEXABVCCharString@@@Z=_UnusedActionBoundary89")
extern "C" void __cdecl UnusedActionBoundary90(){ printf("Unexpected ?SetFriendsWithEverythingFlag@CScriptThing@@UAEX_N@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?SetFriendsWithEverythingFlag@CScriptThing@@UAEX_N@Z=_UnusedActionBoundary90")
extern "C" void __cdecl UnusedActionBoundary91(){ printf("Unexpected ?SetToKillOnLevelUnload@CScriptThing@@UAEX_N@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?SetToKillOnLevelUnload@CScriptThing@@UAEX_N@Z=_UnusedActionBoundary91")
extern "C" void __cdecl UnusedActionBoundary92(){ printf("Unexpected ?Update@CActionSummonerLightningAttackTarget@NTCScriptedControl@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?Update@CActionSummonerLightningAttackTarget@NTCScriptedControl@@UAEXXZ=_UnusedActionBoundary92")
extern "C" void __cdecl UnusedActionBoundary93(){ printf("Unexpected ?Update@CActionTurnToFacePosition@NTCScriptedControl@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?Update@CActionTurnToFacePosition@NTCScriptedControl@@UAEXXZ=_UnusedActionBoundary93")
extern "C" void __cdecl UnusedActionBoundary94(){ printf("Unexpected ?UpdateThingAttachment@CScriptThing@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?UpdateThingAttachment@CScriptThing@@UAEXXZ=_UnusedActionBoundary94")
extern "C" void __cdecl UnusedActionBoundary95(){ printf("Unexpected ??1CScriptThing@@UAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??1CScriptThing@@UAE@XZ=_UnusedActionBoundary95")
extern "C" void __cdecl UnusedActionBoundary96(){ printf("Unexpected ??_GCBaseClass@@UAEPAXI@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??_GCBaseClass@@UAEPAXI@Z=_UnusedActionBoundary96")
extern "C" void __cdecl UnusedActionBoundary97(){ printf("Unexpected ??_GCBaseClassNonCopyable@@MAEPAXI@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??_GCBaseClassNonCopyable@@MAEPAXI@Z=_UnusedActionBoundary97")
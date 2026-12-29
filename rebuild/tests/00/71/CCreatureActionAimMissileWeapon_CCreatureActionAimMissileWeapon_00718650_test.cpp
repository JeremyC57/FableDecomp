#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
// Widths and field offsets are checked against the shared engine declarations.
template<class T> static T ReadField(const void* p,unsigned offset) { T x; memcpy(&x,static_cast<const unsigned char*>(p)+offset,sizeof(T));return x; }

#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#define FABLE_RETAIL_CSOUNDPAIR_ORIGINAL_CTORS
#define FABLE_RETAIL_CCREATUREACTION_AIMMISSILEWEAPON
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGCREATUREBASE_FINISHACTION
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CASUSPENDABLEPROCESS_ACTIVE_PASS27
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ISACTIONLISTEMPTY
#define FABLE_RETAIL_CTHING_PEEKTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CACTIONSUMMONERLIGHTNINGATTACKTARGET_PTARGET
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHING_VIRTUALS
#define FABLE_RETAIL_SCRIPTEDTHING_ACTION_OWNERS
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ISLOCKED
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_CLEANUPALLACTIONS
#define FABLE_RETAIL_CACTIONMOVETO_CONSTRUCTORS
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE_INLINE_CTOR
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CVECTORMAP_ORIGINAL_FIND
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHING
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ADD_ACTION
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCREATUREACTION_UNSHEATHEWEAPONS
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#define FABLE_RETAIL_SUBTITLED_MESSAGE_PASS29
#define FABLE_RETAIL_SUBTITLE_GETMESSAGES_PASS30
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_ADDEVENT
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_ORIGINAL_PASS26
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThing.h"
#include "engine/NTCScriptedControl_CActionMoveTo.h"
#include "engine/ThingAlive.h"
#include "engine/NTCScriptedControl_CActionTurnToFacePosition.h"
#include "engine/NTCScriptedControl_CActionPickUpGenericBox.h"
#include "engine/NTCScriptedControl_CActionStopScripting.h"
#include "engine/CTCCreatureModeManager.h"
#include "stlport/fable_containers.h"
#include "engine/EAIStateGroupType.h"
#include "engine/CThingAICreature.h"
#include "engine/CMainGameComponent.h"
#include "engine/CASuspendableProcess.h"
#include "engine/NTCScriptedControl_CActionPerformExpression.h"
#include "engine/NTCScriptedControl_CActionWaitForThingToFinishPerformingTasks.h"
#include "engine/NTCScriptedControl_CActionFireProjectileWeapon.h"
#include "engine/NTCScriptedControl_CActionWait.h"
#include "engine/NTCScriptedControl_CActionPlayAnimation.h"
#include "engine/NTCScriptedControl_CActionPlayCombatAnimation.h"
#include "engine/NTCScriptedControl_CActionDropGenericBox.h"
#include "engine/NTCScriptedControl_CActionSummonerLightningAttackTarget.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CCombatActionBase.h"
#include "engine/EUnsheatheWeaponType.h"
#include "engine/CCreatureAction_UnsheatheWeapons.h"
#include "engine/NTCScriptedControl_CActionDoCreatureAction.h"
#include "engine/NTCScriptedControl_CActionTalkToThing.h"
#include "engine/CExpressionDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCEntityEvents.h"
#include "engine/NEntityEvents_CEventExpressionPerformedTo.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureAction_AimMissileWeapon.h"
#include "engine/CCreatureAction_ReloadMissileWeapon.h"
#undef private
#undef protected
extern "C" CCreatureAction_AimMissileWeapon* __fastcall CallSelected(CCreatureAction_AimMissileWeapon*,void*,CThingCreatureBase&);
#pragma comment(linker, "/alternatename:@CallSelected@12=??0CCreatureAction_AimMissileWeapon@@QAE@AAVCThingCreatureBase@@@Z")


#include "engine/CAnimationEntry.h"
static unsigned events;
static CThingCreatureBase* ownerAddress;
static CCreatureActionBase* actionAddress;
static const CCharString* stringAddress;
static const CAnimationEntry* animationAddress;
CCharString::CCharString(const char* str,long length) { if(strcmp(str,"PROJECTILE_WEAPON_AIM") || length!=-1 || events!=0)abort();stringAddress=this;++events; }
CCharString::~CCharString(){if(this!=stringAddress || events!=3)abort();++events;}
const CAnimationEntry& __fastcall CCreatureActionBase::GetRandomAnimFromName(const CThingCreatureBase& owner,const CCharString& name) {if(&owner!=ownerAddress || &name!=stringAddress || events!=1)abort(); ++events;return *animationAddress;}
extern "C" CCreatureActionBase* __fastcall ActionBaseBoundary(CCreatureActionBase* self,void*,CThingCreatureBase& owner,float speed,float blend,const CAnimationEntry& animation,const CSoundPair& sound,long start,long end) {
if(self!=actionAddress || &owner!=ownerAddress || &animation!=animationAddress || speed!=-1.0f || blend!=0 || sound.FirstSound || sound.LastSound || start || end || events!=2)abort(); ++events;return self; }
#pragma comment(linker,"/alternatename:??0CCreatureActionBase@@QAE@AAVCThingCreatureBase@@MMABVCAnimationEntry@@ABVCSoundPair@@JJ@Z=@ActionBaseBoundary@36")
static bool goneWatch; static const void* goneAddress; static unsigned goneCount, freeCount;
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) {if(events!=4)abort();++events;}
CBaseIntelligentPointer::~CBaseIntelligentPointer(){if(!goneWatch || this!=goneAddress)abort();++goneCount;}
void __cdecl operator delete(void* p) { if(goneWatch){if(p!=goneAddress || goneCount!=1)abort();++freeCount;} }   // records only, nothing is released
// the class table of the pointer member: its first entry destroys the pointer (flag 0) or destroys and frees it (flag 1), and leaves the item alone
static bool PointerTable(unsigned char* member)
{
    void* item = (void*)0x11223344; memcpy(member + 4, &item, 4);
    CBaseIntelligentPointer* pointer = reinterpret_cast<CBaseIntelligentPointer*>(member);
    goneAddress = pointer; goneWatch = true; goneCount = freeCount = 0;
    void* table = ReadField<void*>(member, 0);
    pointer->~CBaseIntelligentPointer();
    if (goneCount != 1 || freeCount != 0 || ReadField<void*>(member, 4) != item) return false;
    memcpy(member, &table, 4); goneCount = 0;
    delete pointer;
    goneWatch = false;
    return goneCount == 1 && freeCount == 1 && ReadField<void*>(member, 4) == item;
}
typedef CCreatureAction_AimMissileWeapon Action;
int main(){for(int i=0;i<4;++i){union{double align;unsigned char b[sizeof(CThingCreatureBase)];} creature;union{double align;unsigned char b[sizeof(CAnimationEntry)];} anim;union{double align;unsigned char b[sizeof(Action)];} x;memset(x.b,0xee,sizeof x.b);events=0;ownerAddress=reinterpret_cast<CThingCreatureBase*>(creature.b);animationAddress=reinterpret_cast<CAnimationEntry*>(anim.b);Action* action=reinterpret_cast<Action*>(x.b);actionAddress=action; if(CallSelected(action,0,*ownerAddress)!=action || events!=5 || !ReadField<void*>(action,0) || !ReadField<void*>(action,sizeof(Action)-8) || ReadField<void*>(action,sizeof(Action)-4))return 1; if(!PointerTable(x.b+sizeof(Action)-8))return 2;}puts("00718650_TEST PASS");return 0;}

// Uncalled sibling service and virtual-table boundaries in this production object.
extern "C" void __cdecl UnusedActionBoundary0(){ printf("Unexpected ??0CBaseIntelligentPointer@@QAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=_UnusedActionBoundary0")
extern "C" void __cdecl UnusedActionBoundary1(){ printf("Unexpected ??0CCharString@@QAE@PBDJ@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??0CCharString@@QAE@PBDJ@Z=_UnusedActionBoundary1")
extern "C" void __cdecl UnusedActionBoundary2(){ printf("Unexpected ??1CBaseIntelligentPointer@@UAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=_UnusedActionBoundary2")
extern "C" void __cdecl UnusedActionBoundary3(){ printf("Unexpected ??1CCharString@@QAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??1CCharString@@QAE@XZ=_UnusedActionBoundary3")
extern "C" void __cdecl UnusedActionBoundary4(){ printf("Unexpected ??1CCreatureActionBase@@UAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??1CCreatureActionBase@@UAE@XZ=_UnusedActionBoundary4")
extern "C" void __cdecl UnusedActionBoundary5(){ printf("Unexpected ??_G?$CIntelligentPointer@VCThingObject@@@@UAEPAXI@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??_G?$CIntelligentPointer@VCThingObject@@@@UAEPAXI@Z=_UnusedActionBoundary5")
extern "C" void __cdecl UnusedActionBoundary6(){ printf("Unexpected ??_GCCreatureAction_AimMissileWeapon@@UAEPAXI@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??_GCCreatureAction_AimMissileWeapon@@UAEPAXI@Z=_UnusedActionBoundary6")
extern "C" void __cdecl UnusedActionBoundary7(){ printf("Unexpected ?AllowsCombinationAnims@CCreatureActionBase@@MBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?AllowsCombinationAnims@CCreatureActionBase@@MBE_NXZ=_UnusedActionBoundary7")
extern "C" void __cdecl UnusedActionBoundary8(){ printf("Unexpected ?CanAnimationTransitionOut@CCreatureActionBase@@MBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?CanAnimationTransitionOut@CCreatureActionBase@@MBE_NXZ=_UnusedActionBoundary8")
extern "C" void __cdecl UnusedActionBoundary9(){ printf("Unexpected ?Clone@CCreatureAction_AimMissileWeapon@@UBEPAVCCreatureActionBase@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?Clone@CCreatureAction_AimMissileWeapon@@UBEPAVCCreatureActionBase@@XZ=_UnusedActionBoundary9")
extern "C" void __cdecl UnusedActionBoundary10(){ printf("Unexpected ?EditUpdate@CCreatureActionBase@@UAEXM@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?EditUpdate@CCreatureActionBase@@UAEXM@Z=_UnusedActionBoundary10")
extern "C" void __cdecl UnusedActionBoundary11(){ printf("Unexpected ?FinishAction@CCreatureActionBase@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?FinishAction@CCreatureActionBase@@UAEXXZ=_UnusedActionBoundary11")
extern "C" void __cdecl UnusedActionBoundary12(){ printf("Unexpected ?FrameUpdate@CCreatureActionBase@@MAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?FrameUpdate@CCreatureActionBase@@MAEXXZ=_UnusedActionBoundary12")
extern "C" void __cdecl UnusedActionBoundary13(){ printf("Unexpected ?GetActionSpeedParameter@CCreatureActionBase@@MBEMXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetActionSpeedParameter@CCreatureActionBase@@MBEMXZ=_UnusedActionBoundary13")
extern "C" void __cdecl UnusedActionBoundary14(){ printf("Unexpected ?GetActionStartRunningTimeSeconds@CCreatureActionBase@@MBEMXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetActionStartRunningTimeSeconds@CCreatureActionBase@@MBEMXZ=_UnusedActionBoundary14")
extern "C" void __cdecl UnusedActionBoundary15(){ printf("Unexpected ?GetAnimDelayTime@CCreatureActionBase@@UBEJXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetAnimDelayTime@CCreatureActionBase@@UBEJXZ=_UnusedActionBoundary15")
extern "C" void __cdecl UnusedActionBoundary16(){ printf("Unexpected ?GetAnimExtraFlags@CCreatureActionBase@@UBEKXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetAnimExtraFlags@CCreatureActionBase@@UBEKXZ=_UnusedActionBoundary16")
extern "C" void __cdecl UnusedActionBoundary17(){ printf("Unexpected ?GetAnimationIndex@CCreatureActionBase@@UBEJXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetAnimationIndex@CCreatureActionBase@@UBEJXZ=_UnusedActionBoundary17")
extern "C" void __cdecl UnusedActionBoundary18(){ printf("Unexpected ?GetAnimationTransitionInTime@CCreatureActionBase@@UBEJXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetAnimationTransitionInTime@CCreatureActionBase@@UBEJXZ=_UnusedActionBoundary18")
extern "C" void __cdecl UnusedActionBoundary19(){ printf("Unexpected ?GetAnimationTransitionOutTime@CCreatureActionBase@@UBEJXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetAnimationTransitionOutTime@CCreatureActionBase@@UBEJXZ=_UnusedActionBoundary19")
extern "C" void __cdecl UnusedActionBoundary20(){ printf("Unexpected ?GetFrameUpdateTime@CCreatureActionBase@@MBEMXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetFrameUpdateTime@CCreatureActionBase@@MBEMXZ=_UnusedActionBoundary20")
extern "C" void __cdecl UnusedActionBoundary21(){ printf("Unexpected ?GetRandomAnimFromName@CCreatureActionBase@@KIABVCAnimationEntry@@ABVCThingCreatureBase@@ABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetRandomAnimFromName@CCreatureActionBase@@KIABVCAnimationEntry@@ABVCThingCreatureBase@@ABVCCharString@@@Z=_UnusedActionBoundary21")
extern "C" void __cdecl UnusedActionBoundary22(){ printf("Unexpected ?GetStrikeEventHelperName@CCreatureActionBase@@UBE?AVCCharString@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetStrikeEventHelperName@CCreatureActionBase@@UBE?AVCCharString@@XZ=_UnusedActionBoundary22")
extern "C" void __cdecl UnusedActionBoundary23(){ printf("Unexpected ?GetTotalTimeSeconds@CCreatureActionBase@@UBEMXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetTotalTimeSeconds@CCreatureActionBase@@UBEMXZ=_UnusedActionBoundary23")
extern "C" void __cdecl UnusedActionBoundary24(){ printf("Unexpected ?GetWeaponTrailUsedInStrikeAction@CCreatureActionBase@@UBEPAVCTCWeaponTrail@@AAJ@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetWeaponTrailUsedInStrikeAction@CCreatureActionBase@@UBEPAVCTCWeaponTrail@@AAJ@Z=_UnusedActionBoundary24")
extern "C" void __cdecl UnusedActionBoundary25(){ printf("Unexpected ?Initialise@CCreatureActionBase@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?Initialise@CCreatureActionBase@@UAEXXZ=_UnusedActionBoundary25")
extern "C" void __cdecl UnusedActionBoundary26(){ printf("Unexpected ?InitialiseActionMovement@CCreatureActionBase@@MAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?InitialiseActionMovement@CCreatureActionBase@@MAEXXZ=_UnusedActionBoundary26")
extern "C" void __cdecl UnusedActionBoundary27(){ printf("Unexpected ?IsAbleToBeAttacked@CCreatureActionBase@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsAbleToBeAttacked@CCreatureActionBase@@UBE_NXZ=_UnusedActionBoundary27")
extern "C" void __cdecl UnusedActionBoundary28(){ printf("Unexpected ?IsActionReadyForInterruption@CCreatureActionBase@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsActionReadyForInterruption@CCreatureActionBase@@UBE_NXZ=_UnusedActionBoundary28")
extern "C" void __cdecl UnusedActionBoundary29(){ printf("Unexpected ?IsActionReadyForInterruptionByMovement@CCreatureActionBase@@UBE_NABVC3DVector@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsActionReadyForInterruptionByMovement@CCreatureActionBase@@UBE_NABVC3DVector@@@Z=_UnusedActionBoundary29")
extern "C" void __cdecl UnusedActionBoundary30(){ printf("Unexpected ?IsActionWithStrikeEventHelperName@CCreatureActionBase@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsActionWithStrikeEventHelperName@CCreatureActionBase@@UBE_NXZ=_UnusedActionBoundary30")
extern "C" void __cdecl UnusedActionBoundary31(){ printf("Unexpected ?IsAffectedByHaste@CCreatureActionBase@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsAffectedByHaste@CCreatureActionBase@@UBE_NXZ=_UnusedActionBoundary31")
extern "C" void __cdecl UnusedActionBoundary32(){ printf("Unexpected ?IsAffectedByHeroStats@CCreatureActionBase@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsAffectedByHeroStats@CCreatureActionBase@@UBE_NXZ=_UnusedActionBoundary32")
extern "C" void __cdecl UnusedActionBoundary33(){ printf("Unexpected ?IsAllowingAnimationMovementToMoveSpeakAndWaitCameras@CCreatureActionBase@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsAllowingAnimationMovementToMoveSpeakAndWaitCameras@CCreatureActionBase@@UBE_NXZ=_UnusedActionBoundary33")
extern "C" void __cdecl UnusedActionBoundary34(){ printf("Unexpected ?IsAlwaysPhysicsPushableBySelfAvoidance@CCreatureActionBase@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsAlwaysPhysicsPushableBySelfAvoidance@CCreatureActionBase@@UBE_NXZ=_UnusedActionBoundary34")
extern "C" void __cdecl UnusedActionBoundary35(){ printf("Unexpected ?IsAlwaysUseAnimationMovement@CCreatureActionBase@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsAlwaysUseAnimationMovement@CCreatureActionBase@@UBE_NXZ=_UnusedActionBoundary35")
extern "C" void __cdecl UnusedActionBoundary36(){ printf("Unexpected ?IsBlockCounter@CCreatureActionBase@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsBlockCounter@CCreatureActionBase@@UBE_NXZ=_UnusedActionBoundary36")
extern "C" void __cdecl UnusedActionBoundary37(){ printf("Unexpected ?IsBlockable@CCreatureActionBase@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsBlockable@CCreatureActionBase@@UBE_NXZ=_UnusedActionBoundary37")
extern "C" void __cdecl UnusedActionBoundary38(){ printf("Unexpected ?IsClearingMovementVector@CCreatureActionBase@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsClearingMovementVector@CCreatureActionBase@@UBE_NXZ=_UnusedActionBoundary38")
extern "C" void __cdecl UnusedActionBoundary39(){ printf("Unexpected ?IsDecapitatingAttack@CCreatureActionBase@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsDecapitatingAttack@CCreatureActionBase@@UBE_NXZ=_UnusedActionBoundary39")
extern "C" void __cdecl UnusedActionBoundary40(){ printf("Unexpected ?IsKnockdownStrike@CCreatureActionBase@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsKnockdownStrike@CCreatureActionBase@@UBE_NXZ=_UnusedActionBoundary40")
extern "C" void __cdecl UnusedActionBoundary41(){ printf("Unexpected ?IsMeleeFlourish@CCreatureActionBase@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsMeleeFlourish@CCreatureActionBase@@UBE_NXZ=_UnusedActionBoundary41")
extern "C" void __cdecl UnusedActionBoundary42(){ printf("Unexpected ?IsMovementUsingPhysics@CCreatureActionBase@@MBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsMovementUsingPhysics@CCreatureActionBase@@MBE_NXZ=_UnusedActionBoundary42")
extern "C" void __cdecl UnusedActionBoundary43(){ printf("Unexpected ?IsOverrideableByActionOfSamePriority@CCreatureActionBase@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsOverrideableByActionOfSamePriority@CCreatureActionBase@@UBE_NXZ=_UnusedActionBoundary43")
extern "C" void __cdecl UnusedActionBoundary44(){ printf("Unexpected ?IsPartOfComboChain@CCreatureActionBase@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsPartOfComboChain@CCreatureActionBase@@UBE_NXZ=_UnusedActionBoundary44")
extern "C" void __cdecl UnusedActionBoundary45(){ printf("Unexpected ?IsPhysicsPushableByHero@CCreatureActionBase@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsPhysicsPushableByHero@CCreatureActionBase@@UBE_NXZ=_UnusedActionBoundary45")
extern "C" void __cdecl UnusedActionBoundary46(){ printf("Unexpected ?IsPlayHitResponse@CCreatureActionBase@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsPlayHitResponse@CCreatureActionBase@@UBE_NXZ=_UnusedActionBoundary46")
extern "C" void __cdecl UnusedActionBoundary47(){ printf("Unexpected ?IsPlayingAnimation@CCreatureActionBase@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsPlayingAnimation@CCreatureActionBase@@UBE_NXZ=_UnusedActionBoundary47")
extern "C" void __cdecl UnusedActionBoundary48(){ printf("Unexpected ?IsPreventingLookTurning@CCreatureActionBase@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsPreventingLookTurning@CCreatureActionBase@@UBE_NXZ=_UnusedActionBoundary48")
extern "C" void __cdecl UnusedActionBoundary49(){ printf("Unexpected ?IsPreventingNormalMovement@CCreatureActionBase@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsPreventingNormalMovement@CCreatureActionBase@@UBE_NXZ=_UnusedActionBoundary49")
extern "C" void __cdecl UnusedActionBoundary50(){ printf("Unexpected ?IsPreventingQuickAccessItemUsage@CCreatureActionBase@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsPreventingQuickAccessItemUsage@CCreatureActionBase@@UBE_NXZ=_UnusedActionBoundary50")
extern "C" void __cdecl UnusedActionBoundary51(){ printf("Unexpected ?IsQueuable@CCreatureActionBase@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsQueuable@CCreatureActionBase@@UBE_NXZ=_UnusedActionBoundary51")
extern "C" void __cdecl UnusedActionBoundary52(){ printf("Unexpected ?IsStrikeAction@CCreatureActionBase@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsStrikeAction@CCreatureActionBase@@UBE_NXZ=_UnusedActionBoundary52")
extern "C" void __cdecl UnusedActionBoundary53(){ printf("Unexpected ?IsStrikeEvent@CCreatureActionBase@@UBE_NJ@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsStrikeEvent@CCreatureActionBase@@UBE_NJ@Z=_UnusedActionBoundary53")
extern "C" void __cdecl UnusedActionBoundary54(){ printf("Unexpected ?IsStrikeEventActive@CCreatureActionBase@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsStrikeEventActive@CCreatureActionBase@@UBE_NXZ=_UnusedActionBoundary54")
extern "C" void __cdecl UnusedActionBoundary55(){ printf("Unexpected ?IsStrikeEventFinishedBeingActive@CCreatureActionBase@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsStrikeEventFinishedBeingActive@CCreatureActionBase@@UBE_NXZ=_UnusedActionBoundary55")
extern "C" void __cdecl UnusedActionBoundary56(){ printf("Unexpected ?IsToCauseRecoil@CCreatureActionBase@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsToCauseRecoil@CCreatureActionBase@@UBE_NXZ=_UnusedActionBoundary56")
extern "C" void __cdecl UnusedActionBoundary57(){ printf("Unexpected ?IsToEvadeAllHits@CCreatureActionBase@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsToEvadeAllHits@CCreatureActionBase@@UBE_NXZ=_UnusedActionBoundary57")
extern "C" void __cdecl UnusedActionBoundary58(){ printf("Unexpected ?IsToHaveEmptyHands@CCreatureActionBase@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsToHaveEmptyHands@CCreatureActionBase@@UBE_NXZ=_UnusedActionBoundary58")
extern "C" void __cdecl UnusedActionBoundary59(){ printf("Unexpected ?IsToReplaceItemIfRemoved@CCreatureActionBase@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsToReplaceItemIfRemoved@CCreatureActionBase@@UBE_NXZ=_UnusedActionBoundary59")
extern "C" void __cdecl UnusedActionBoundary60(){ printf("Unexpected ?IsUsingAnimationMovement@CCreatureActionBase@@MBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsUsingAnimationMovement@CCreatureActionBase@@MBE_NXZ=_UnusedActionBoundary60")
extern "C" void __cdecl UnusedActionBoundary61(){ printf("Unexpected ?IsUsingForcedMovement@CCreatureActionBase@@MBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsUsingForcedMovement@CCreatureActionBase@@MBE_NXZ=_UnusedActionBoundary61")
extern "C" void __cdecl UnusedActionBoundary62(){ printf("Unexpected ?IsVitalStrike@CCreatureActionBase@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsVitalStrike@CCreatureActionBase@@UBE_NXZ=_UnusedActionBoundary62")
extern "C" void __cdecl UnusedActionBoundary63(){ printf("Unexpected ?OnAnimationLoaded@CCreatureActionBase@@MAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?OnAnimationLoaded@CCreatureActionBase@@MAEXXZ=_UnusedActionBoundary63")
extern "C" void __cdecl UnusedActionBoundary64(){ printf("Unexpected ?OnBlowBlocked@CCreatureActionBase@@UAEX_N@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?OnBlowBlocked@CCreatureActionBase@@UAEX_N@Z=_UnusedActionBoundary64")
extern "C" void __cdecl UnusedActionBoundary65(){ printf("Unexpected ?OnFollowUpActionFailedToAdd@CCreatureActionBase@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?OnFollowUpActionFailedToAdd@CCreatureActionBase@@UAEXXZ=_UnusedActionBoundary65")
extern "C" void __cdecl UnusedActionBoundary66(){ printf("Unexpected ?OnFrameUpdate@CCreatureActionBase@@UAEXM@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?OnFrameUpdate@CCreatureActionBase@@UAEXM@Z=_UnusedActionBoundary66")
extern "C" void __cdecl UnusedActionBoundary67(){ printf("Unexpected ?OverrideFaceWithDefault@CCreatureActionBase@@MBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?OverrideFaceWithDefault@CCreatureActionBase@@MBE_NXZ=_UnusedActionBoundary67")
extern "C" void __cdecl UnusedActionBoundary68(){ printf("Unexpected ?PerformAction@CCreatureAction_AimMissileWeapon@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?PerformAction@CCreatureAction_AimMissileWeapon@@UAEXXZ=_UnusedActionBoundary68")
extern "C" void __cdecl UnusedActionBoundary69(){ printf("Unexpected ?PreventSneaking@CCreatureActionBase@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?PreventSneaking@CCreatureActionBase@@UBE_NXZ=_UnusedActionBoundary69")
extern "C" void __cdecl UnusedActionBoundary70(){ printf("Unexpected ?SetHitDirection@CCreatureActionBase@@UAEXVC3DVector@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?SetHitDirection@CCreatureActionBase@@UAEXVC3DVector@@@Z=_UnusedActionBoundary70")
extern "C" void __cdecl UnusedActionBoundary71(){ printf("Unexpected ?SetHitPosition@CCreatureActionBase@@UAEXVC3DVector@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?SetHitPosition@CCreatureActionBase@@UAEXVC3DVector@@@Z=_UnusedActionBoundary71")
extern "C" void __cdecl UnusedActionBoundary72(){ printf("Unexpected ?SetHitter@CCreatureActionBase@@UAEXABVCThing@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?SetHitter@CCreatureActionBase@@UAEXABVCThing@@@Z=_UnusedActionBoundary72")
extern "C" void __cdecl UnusedActionBoundary73(){ printf("Unexpected ?UpdateActionMoveToPos@CCreatureActionBase@@MAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?UpdateActionMoveToPos@CCreatureActionBase@@MAEXXZ=_UnusedActionBoundary73")
extern "C" void __cdecl UnusedActionBoundary74(){ printf("Unexpected ?UpdateActionRunningTime@CCreatureActionBase@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?UpdateActionRunningTime@CCreatureActionBase@@UAEXXZ=_UnusedActionBoundary74")
extern "C" void __cdecl UnusedActionBoundary75(){ printf("Unexpected ?Validate@CBaseObject@@UBEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?Validate@CBaseObject@@UBEXXZ=_UnusedActionBoundary75")
extern "C" void __cdecl UnusedActionBoundary76(){ printf("Unexpected ?WaitForMeshToLoad@CCreatureActionBase@@MBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?WaitForMeshToLoad@CCreatureActionBase@@MBE_NXZ=_UnusedActionBoundary76")
extern "C" void __cdecl UnusedActionBoundary77(){ printf("Unexpected ??_GCBaseIntelligentPointer@@UAEPAXI@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??_GCBaseIntelligentPointer@@UAEPAXI@Z=_UnusedActionBoundary77")
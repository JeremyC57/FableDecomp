// Behaviour test for 0x008EDA90 CCombatAction_FallStunned::CCombatAction_FallStunned: builds the base action (code 250, target = thing
// or else the owner) and sets the combat animation to the given name, or to "RESPONSE_GENERIC_HIT_BACK_KNOCKDOWN" (retail 0x0127717C)
// when the name is empty.
// NF420 (2026-11-25): LINKED test -- it links the row object (the constructor is declared here, not defined); the callees are defined
// under the row's own spellings and record what they receive, so the test asserts the literal; a mutated literal fails.
// NF541 (2026-11-30): the constructor declaration follows the row's PDB self (owner by reference, the other creature a
//   CThingCreatureBase pointer); the asserts are unchanged.
// Account C (2026-12-26): the base constructor 0x00857F30 takes owner and target by reference, as in the PDBs. The row's class table now names
//   all 81 virtual functions; those the test does not call are traps at the end of the fixtures. The asserts are unchanged.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
extern "C" void __cdecl NF420TrapHit(const char* sym) { printf("FAIL unexpected call %s\n", sym); exit(3); }
extern "C" char NF420TrapData[4096] = { 0 };
#include <new>
#pragma pack(push, 1)
template <class T> class CBasicString { public: char* PData; unsigned long StringLength; unsigned long DataLength : 31; bool UseFastExtend : 1; bool operator==(const char* text) const; };
class CCharStringData { public: CBasicString<char> Data; long NoRefs; };
#pragma pack(pop)
class CCharString { public: CCharStringData* PStringData; CCharString(const char* text, long length); ~CCharString(); };
class CThing { public: };
class CThingCreatureBase : public CThing { public: };
class CSoundPair { public: long FirstSound; long LastSound; };
class CCombatActionBase { public:
    virtual void v00();
    unsigned char _body[0x114 - 4];
    CCombatActionBase(CThingCreatureBase& owner, CThing& target, long actionCode, const CSoundPair& sound);
    void SetCombatAnimation(const CCharString&);
};
class CCombatAction_FallStunned : public CCombatActionBase { public:
    virtual void v00();
    CCombatAction_FallStunned(CThingCreatureBase& owner, CThingCreatureBase* thing, const CCharString& animName);
};
static char g_anim[64]; static CThing* g_target = 0; static long g_code = 0; static int g_bad = 0; static CCharStringData g_data[4]; static int g_n = 0;
template <> bool CBasicString<char>::operator==(const char* text) const { return strcmp(PData, text) == 0; }
CCharString::CCharString(const char* text, long length) { CCharStringData* d = &g_data[g_n++ & 3]; d->Data.PData = (char*)text; PStringData = d; if (length != -1) g_bad = 1; }
CCharString::~CCharString() { }
void CCombatActionBase::v00() { }
void CCombatAction_FallStunned::v00() { }
CCombatActionBase::CCombatActionBase(CThingCreatureBase&, CThing& target, long actionCode, const CSoundPair& sound)
{ g_target = &target; g_code = actionCode; if (sound.FirstSound || sound.LastSound) g_bad = 1; }
void CCombatActionBase::SetCombatAnimation(const CCharString& name) { strcpy(g_anim, name.PStringData->Data.PData); }
// Row-object externals this test does not model (generated): a call reaches a trap that prints FAIL and exits; a data
// symbol reads a zeroed buffer.
extern "C" void __cdecl NF420Trap0() { NF420TrapHit("?GetDamageMultiplier@CCombatActionBase@@UBEMXZ"); }
#pragma comment(linker, "/alternatename:?GetDamageMultiplier@CCombatActionBase@@UBEMXZ=_NF420Trap0")
extern "C" void __cdecl NF420Trap1() { NF420TrapHit("?GetIsToFaceTargetMinDist@CCombatActionBase@@UBEMXZ"); }
#pragma comment(linker, "/alternatename:?GetIsToFaceTargetMinDist@CCombatActionBase@@UBEMXZ=_NF420Trap1")
extern "C" void __cdecl NF420Trap2() { NF420TrapHit("?GetIsToFaceTargetCone@CCombatActionBase@@UBEMXZ"); }
#pragma comment(linker, "/alternatename:?GetIsToFaceTargetCone@CCombatActionBase@@UBEMXZ=_NF420Trap2")
extern "C" void __cdecl NF420Trap3() { NF420TrapHit("?IsToHitProneThings@CCombatActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsToHitProneThings@CCombatActionBase@@UBE_NXZ=_NF420Trap3")
extern "C" void __cdecl NF420Trap4() { NF420TrapHit("?IsToPerformActionOnStrike@CCombatActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsToPerformActionOnStrike@CCombatActionBase@@UBE_NXZ=_NF420Trap4")
extern "C" void __cdecl NF420Trap5() { NF420TrapHit("?GetActionMovementVector@CCombatActionBase@@UBE?AVC3DVector@@XZ"); }
#pragma comment(linker, "/alternatename:?GetActionMovementVector@CCombatActionBase@@UBE?AVC3DVector@@XZ=_NF420Trap5")
extern "C" void __cdecl NF420Trap6() { NF420TrapHit("?IsToFaceTargetAtStart@CCombatActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsToFaceTargetAtStart@CCombatActionBase@@UBE_NXZ=_NF420Trap6")
extern "C" void __cdecl NF420Trap7() { NF420TrapHit("?IsToFaceTarget@CCombatActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsToFaceTarget@CCombatActionBase@@UBE_NXZ=_NF420Trap7")
extern "C" void __cdecl NF420Trap8() { NF420TrapHit("?IsToAlignWithGroundNormal@CCombatActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsToAlignWithGroundNormal@CCombatActionBase@@UBE_NXZ=_NF420Trap8")
extern "C" void __cdecl NF420Trap9() { NF420TrapHit("?IsToUseRotationInAnimation@CCombatActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsToUseRotationInAnimation@CCombatActionBase@@UBE_NXZ=_NF420Trap9")
extern "C" void __cdecl NF420Trap10() { NF420TrapHit("?GetNextPos@CCombatActionBase@@UBE?AVC3DVector@@XZ"); }
#pragma comment(linker, "/alternatename:?GetNextPos@CCombatActionBase@@UBE?AVC3DVector@@XZ=_NF420Trap10")
extern "C" void __cdecl NF420Trap11() { NF420TrapHit("?WaitForMeshToLoad@CCreatureActionBase@@MBE_NXZ"); }
#pragma comment(linker, "/alternatename:?WaitForMeshToLoad@CCreatureActionBase@@MBE_NXZ=_NF420Trap11")
extern "C" void __cdecl NF420Trap12() { NF420TrapHit("?OnAnimationLoaded@CCombatActionBase@@MAEXXZ"); }
#pragma comment(linker, "/alternatename:?OnAnimationLoaded@CCombatActionBase@@MAEXXZ=_NF420Trap12")
extern "C" void __cdecl NF420Trap13() { NF420TrapHit("?CanAnimationTransitionOut@CCreatureActionBase@@MBE_NXZ"); }
#pragma comment(linker, "/alternatename:?CanAnimationTransitionOut@CCreatureActionBase@@MBE_NXZ=_NF420Trap13")
extern "C" void __cdecl NF420Trap14() { NF420TrapHit("?AllowsCombinationAnims@CCombatActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?AllowsCombinationAnims@CCombatActionBase@@UBE_NXZ=_NF420Trap14")
extern "C" void __cdecl NF420Trap15() { NF420TrapHit("?OverrideFaceWithDefault@CCreatureActionBase@@MBE_NXZ"); }
#pragma comment(linker, "/alternatename:?OverrideFaceWithDefault@CCreatureActionBase@@MBE_NXZ=_NF420Trap15")
extern "C" void __cdecl NF420Trap16() { NF420TrapHit("?GetActionStartRunningTimeSeconds@CCreatureActionBase@@MBEMXZ"); }
#pragma comment(linker, "/alternatename:?GetActionStartRunningTimeSeconds@CCreatureActionBase@@MBEMXZ=_NF420Trap16")
extern "C" void __cdecl NF420Trap17() { NF420TrapHit("?GetActionSpeedParameter@CCreatureActionBase@@MBEMXZ"); }
#pragma comment(linker, "/alternatename:?GetActionSpeedParameter@CCreatureActionBase@@MBEMXZ=_NF420Trap17")
extern "C" void __cdecl NF420Trap18() { NF420TrapHit("?GetFrameUpdateTime@CCombatActionBase@@UBEMXZ"); }
#pragma comment(linker, "/alternatename:?GetFrameUpdateTime@CCombatActionBase@@UBEMXZ=_NF420Trap18")
extern "C" void __cdecl NF420Trap19() { NF420TrapHit("?InitialiseActionMovement@CCombatActionBase@@MAEXXZ"); }
#pragma comment(linker, "/alternatename:?InitialiseActionMovement@CCombatActionBase@@MAEXXZ=_NF420Trap19")
extern "C" void __cdecl NF420Trap20() { NF420TrapHit("?UpdateActionMoveToPos@CCombatActionBase@@MAEXXZ"); }
#pragma comment(linker, "/alternatename:?UpdateActionMoveToPos@CCombatActionBase@@MAEXXZ=_NF420Trap20")
extern "C" void __cdecl NF420Trap21() { NF420TrapHit("?IsMovementUsingPhysics@CCombatActionBase@@MBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsMovementUsingPhysics@CCombatActionBase@@MBE_NXZ=_NF420Trap21")
extern "C" void __cdecl NF420Trap22() { NF420TrapHit("?IsUsingForcedMovement@CCreatureActionBase@@MBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsUsingForcedMovement@CCreatureActionBase@@MBE_NXZ=_NF420Trap22")
extern "C" void __cdecl NF420Trap23() { NF420TrapHit("?IsUsingAnimationMovement@CCombatActionBase@@MBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsUsingAnimationMovement@CCombatActionBase@@MBE_NXZ=_NF420Trap23")
extern "C" void __cdecl NF420Trap24() { NF420TrapHit("?FrameUpdate@CCombatActionBase@@UAEXXZ"); }
#pragma comment(linker, "/alternatename:?FrameUpdate@CCombatActionBase@@UAEXXZ=_NF420Trap24")
extern "C" void __cdecl NF420Trap25() { NF420TrapHit("?PreventSneaking@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?PreventSneaking@CCreatureActionBase@@UBE_NXZ=_NF420Trap25")
extern "C" void __cdecl NF420Trap26() { NF420TrapHit("?IsDecapitatingAttack@CCombatActionBase@@MBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsDecapitatingAttack@CCombatActionBase@@MBE_NXZ=_NF420Trap26")
extern "C" void __cdecl NF420Trap27() { NF420TrapHit("?UpdateActionRunningTime@CCombatActionBase@@UAEXXZ"); }
#pragma comment(linker, "/alternatename:?UpdateActionRunningTime@CCombatActionBase@@UAEXXZ=_NF420Trap27")
extern "C" void __cdecl NF420Trap28() { NF420TrapHit("?OnFollowUpActionFailedToAdd@CCreatureActionBase@@UAEXXZ"); }
#pragma comment(linker, "/alternatename:?OnFollowUpActionFailedToAdd@CCreatureActionBase@@UAEXXZ=_NF420Trap28")
extern "C" void __cdecl NF420Trap29() { NF420TrapHit("?OnBlowBlocked@CCombatActionBase@@UAEX_N@Z"); }
#pragma comment(linker, "/alternatename:?OnBlowBlocked@CCombatActionBase@@UAEX_N@Z=_NF420Trap29")
extern "C" void __cdecl NF420Trap30() { NF420TrapHit("?IsPreventingLookTurning@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsPreventingLookTurning@CCreatureActionBase@@UBE_NXZ=_NF420Trap30")
extern "C" void __cdecl NF420Trap31() { NF420TrapHit("?IsPreventingNormalMovement@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsPreventingNormalMovement@CCreatureActionBase@@UBE_NXZ=_NF420Trap31")
extern "C" void __cdecl NF420Trap32() { NF420TrapHit("?IsPlayHitResponse@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsPlayHitResponse@CCreatureActionBase@@UBE_NXZ=_NF420Trap32")
extern "C" void __cdecl NF420Trap33() { NF420TrapHit("?IsAbleToBeAttacked@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsAbleToBeAttacked@CCreatureActionBase@@UBE_NXZ=_NF420Trap33")
extern "C" void __cdecl NF420Trap34() { NF420TrapHit("?IsToCauseRecoil@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsToCauseRecoil@CCreatureActionBase@@UBE_NXZ=_NF420Trap34")
extern "C" void __cdecl NF420Trap35() { NF420TrapHit("?IsToEvadeAllHits@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsToEvadeAllHits@CCreatureActionBase@@UBE_NXZ=_NF420Trap35")
extern "C" void __cdecl NF420Trap36() { NF420TrapHit("?GetTotalTimeSeconds@CCombatActionBase@@UBEMXZ"); }
#pragma comment(linker, "/alternatename:?GetTotalTimeSeconds@CCombatActionBase@@UBEMXZ=_NF420Trap36")
extern "C" void __cdecl NF420Trap37() { NF420TrapHit("?GetWeaponTrailUsedInStrikeAction@CCombatActionBase@@MBEPAVCTCWeaponTrail@@AAJ@Z"); }
#pragma comment(linker, "/alternatename:?GetWeaponTrailUsedInStrikeAction@CCombatActionBase@@MBEPAVCTCWeaponTrail@@AAJ@Z=_NF420Trap37")
extern "C" void __cdecl NF420Trap38() { NF420TrapHit("?SetHitPosition@CCreatureActionBase@@UAEXVC3DVector@@@Z"); }
#pragma comment(linker, "/alternatename:?SetHitPosition@CCreatureActionBase@@UAEXVC3DVector@@@Z=_NF420Trap38")
extern "C" void __cdecl NF420Trap39() { NF420TrapHit("?SetHitDirection@CCreatureActionBase@@UAEXVC3DVector@@@Z"); }
#pragma comment(linker, "/alternatename:?SetHitDirection@CCreatureActionBase@@UAEXVC3DVector@@@Z=_NF420Trap39")
extern "C" void __cdecl NF420Trap40() { NF420TrapHit("?SetHitter@CCreatureActionBase@@UAEXABVCThing@@@Z"); }
#pragma comment(linker, "/alternatename:?SetHitter@CCreatureActionBase@@UAEXABVCThing@@@Z=_NF420Trap40")
extern "C" void __cdecl NF420Trap41() { NF420TrapHit("?IsPreventingQuickAccessItemUsage@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsPreventingQuickAccessItemUsage@CCreatureActionBase@@UBE_NXZ=_NF420Trap41")
extern "C" void __cdecl NF420Trap42() { NF420TrapHit("?IsAllowingAnimationMovementToMoveSpeakAndWaitCameras@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsAllowingAnimationMovementToMoveSpeakAndWaitCameras@CCreatureActionBase@@UBE_NXZ=_NF420Trap42")
extern "C" void __cdecl NF420Trap43() { NF420TrapHit("?IsToReplaceItemIfRemoved@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsToReplaceItemIfRemoved@CCreatureActionBase@@UBE_NXZ=_NF420Trap43")
extern "C" void __cdecl NF420Trap44() { NF420TrapHit("?IsToHaveEmptyHands@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsToHaveEmptyHands@CCreatureActionBase@@UBE_NXZ=_NF420Trap44")
extern "C" void __cdecl NF420Trap45() { NF420TrapHit("?IsClearingMovementVector@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsClearingMovementVector@CCreatureActionBase@@UBE_NXZ=_NF420Trap45")
extern "C" void __cdecl NF420Trap46() { NF420TrapHit("?IsAlwaysUseAnimationMovement@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsAlwaysUseAnimationMovement@CCreatureActionBase@@UBE_NXZ=_NF420Trap46")
extern "C" void __cdecl NF420Trap47() { NF420TrapHit("?IsAlwaysPhysicsPushableBySelfAvoidance@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsAlwaysPhysicsPushableBySelfAvoidance@CCreatureActionBase@@UBE_NXZ=_NF420Trap47")
extern "C" void __cdecl NF420Trap48() { NF420TrapHit("?IsPhysicsPushableByHero@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsPhysicsPushableByHero@CCreatureActionBase@@UBE_NXZ=_NF420Trap48")
extern "C" void __cdecl NF420Trap49() { NF420TrapHit("?IsAffectedByHeroStats@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsAffectedByHeroStats@CCreatureActionBase@@UBE_NXZ=_NF420Trap49")
extern "C" void __cdecl NF420Trap50() { NF420TrapHit("?IsAffectedByHaste@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsAffectedByHaste@CCreatureActionBase@@UBE_NXZ=_NF420Trap50")
extern "C" void __cdecl NF420Trap51() { NF420TrapHit("?IsBlockable@CCombatActionBase@@MBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsBlockable@CCombatActionBase@@MBE_NXZ=_NF420Trap51")
extern "C" void __cdecl NF420Trap52() { NF420TrapHit("?IsActionReadyForInterruptionByMovement@CCombatActionBase@@UBE_NABVC3DVector@@@Z"); }
#pragma comment(linker, "/alternatename:?IsActionReadyForInterruptionByMovement@CCombatActionBase@@UBE_NABVC3DVector@@@Z=_NF420Trap52")
extern "C" void __cdecl NF420Trap53() { NF420TrapHit("?IsActionReadyForInterruption@CCombatActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsActionReadyForInterruption@CCombatActionBase@@UBE_NXZ=_NF420Trap53")
extern "C" void __cdecl NF420Trap54() { NF420TrapHit("?IsQueuable@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsQueuable@CCreatureActionBase@@UBE_NXZ=_NF420Trap54")
extern "C" void __cdecl NF420Trap55() { NF420TrapHit("?OnFrameUpdate@CCreatureActionBase@@UAEXM@Z"); }
#pragma comment(linker, "/alternatename:?OnFrameUpdate@CCreatureActionBase@@UAEXM@Z=_NF420Trap55")
extern "C" void __cdecl NF420Trap56() { NF420TrapHit("?IsOverrideableByActionOfSamePriority@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsOverrideableByActionOfSamePriority@CCreatureActionBase@@UBE_NXZ=_NF420Trap56")
extern "C" void __cdecl NF420Trap57() { NF420TrapHit("?GetStrikeEventHelperName@CCombatActionBase@@UBE?AVCCharString@@XZ"); }
#pragma comment(linker, "/alternatename:?GetStrikeEventHelperName@CCombatActionBase@@UBE?AVCCharString@@XZ=_NF420Trap57")
extern "C" void __cdecl NF420Trap58() { NF420TrapHit("?IsActionWithStrikeEventHelperName@CCombatActionBase@@MBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsActionWithStrikeEventHelperName@CCombatActionBase@@MBE_NXZ=_NF420Trap58")
extern "C" void __cdecl NF420Trap59() { NF420TrapHit("?IsMeleeFlourish@CCombatActionBase@@MBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsMeleeFlourish@CCombatActionBase@@MBE_NXZ=_NF420Trap59")
extern "C" void __cdecl NF420Trap60() { NF420TrapHit("?IsBlockCounter@CCombatActionBase@@MBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsBlockCounter@CCombatActionBase@@MBE_NXZ=_NF420Trap60")
extern "C" void __cdecl NF420Trap61() { NF420TrapHit("?IsKnockdownStrike@CCombatActionBase@@MBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsKnockdownStrike@CCombatActionBase@@MBE_NXZ=_NF420Trap61")
extern "C" void __cdecl NF420Trap62() { NF420TrapHit("?IsVitalStrike@CCombatActionBase@@MBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsVitalStrike@CCombatActionBase@@MBE_NXZ=_NF420Trap62")
extern "C" void __cdecl NF420Trap63() { NF420TrapHit("?IsStrikeEventFinishedBeingActive@CCombatActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsStrikeEventFinishedBeingActive@CCombatActionBase@@UBE_NXZ=_NF420Trap63")
extern "C" void __cdecl NF420Trap64() { NF420TrapHit("?IsPartOfComboChain@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsPartOfComboChain@CCreatureActionBase@@UBE_NXZ=_NF420Trap64")
extern "C" void __cdecl NF420Trap65() { NF420TrapHit("?IsStrikeAction@CCombatActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsStrikeAction@CCombatActionBase@@UBE_NXZ=_NF420Trap65")
extern "C" void __cdecl NF420Trap66() { NF420TrapHit("?IsStrikeEventActive@CCombatActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsStrikeEventActive@CCombatActionBase@@UBE_NXZ=_NF420Trap66")
extern "C" void __cdecl NF420Trap67() { NF420TrapHit("?IsStrikeEvent@CCombatActionBase@@UBE_NJ@Z"); }
#pragma comment(linker, "/alternatename:?IsStrikeEvent@CCombatActionBase@@UBE_NJ@Z=_NF420Trap67")
extern "C" void __cdecl NF420Trap68() { NF420TrapHit("?Initialise@CCombatAction_FallStunned@@UAEXXZ"); }
#pragma comment(linker, "/alternatename:?Initialise@CCombatAction_FallStunned@@UAEXXZ=_NF420Trap68")
extern "C" void __cdecl NF420Trap69() { NF420TrapHit("?Clone@CCombatAction_FallStunned@@UBEPAVCCreatureActionBase@@XZ"); }
#pragma comment(linker, "/alternatename:?Clone@CCombatAction_FallStunned@@UBEPAVCCreatureActionBase@@XZ=_NF420Trap69")
extern "C" void __cdecl NF420Trap70() { NF420TrapHit("?GetAnimExtraFlags@CCombatActionBase@@UBEKXZ"); }
#pragma comment(linker, "/alternatename:?GetAnimExtraFlags@CCombatActionBase@@UBEKXZ=_NF420Trap70")
extern "C" void __cdecl NF420Trap71() { NF420TrapHit("?GetAnimationTransitionOutTime@CCreatureActionBase@@UBEJXZ"); }
#pragma comment(linker, "/alternatename:?GetAnimationTransitionOutTime@CCreatureActionBase@@UBEJXZ=_NF420Trap71")
extern "C" void __cdecl NF420Trap72() { NF420TrapHit("?GetAnimationTransitionInTime@CCombatActionBase@@UBEJXZ"); }
#pragma comment(linker, "/alternatename:?GetAnimationTransitionInTime@CCombatActionBase@@UBEJXZ=_NF420Trap72")
extern "C" void __cdecl NF420Trap73() { NF420TrapHit("?GetAnimationIndex@CCombatActionBase@@UBEJXZ"); }
#pragma comment(linker, "/alternatename:?GetAnimationIndex@CCombatActionBase@@UBEJXZ=_NF420Trap73")
extern "C" void __cdecl NF420Trap74() { NF420TrapHit("?GetAnimDelayTime@CCombatActionBase@@UBEJXZ"); }
#pragma comment(linker, "/alternatename:?GetAnimDelayTime@CCombatActionBase@@UBEJXZ=_NF420Trap74")
extern "C" void __cdecl NF420Trap75() { NF420TrapHit("?IsPlayingAnimation@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsPlayingAnimation@CCreatureActionBase@@UBE_NXZ=_NF420Trap75")
extern "C" void __cdecl NF420Trap76() { NF420TrapHit("?FinishAction@CCombatActionBase@@MAEXXZ"); }
#pragma comment(linker, "/alternatename:?FinishAction@CCombatActionBase@@MAEXXZ=_NF420Trap76")
extern "C" void __cdecl NF420Trap77() { NF420TrapHit("?PerformAction@CCombatActionBase@@UAEXXZ"); }
#pragma comment(linker, "/alternatename:?PerformAction@CCombatActionBase@@UAEXXZ=_NF420Trap77")
extern "C" void __cdecl NF420Trap78() { NF420TrapHit("?EditUpdate@CCreatureActionBase@@UAEXM@Z"); }
#pragma comment(linker, "/alternatename:?EditUpdate@CCreatureActionBase@@UAEXM@Z=_NF420Trap78")
extern "C" void __cdecl NF420Trap79() { NF420TrapHit("?Validate@CBaseObject@@UBEXXZ"); }
#pragma comment(linker, "/alternatename:?Validate@CBaseObject@@UBEXXZ=_NF420Trap79")
extern "C" void __cdecl NF420Trap80() { NF420TrapHit("??_GCCombatAction_FallStunned@@UAEPAXI@Z"); }
#pragma comment(linker, "/alternatename:??_GCCombatAction_FallStunned@@UAEPAXI@Z=_NF420Trap80")
extern "C" void __cdecl NF420Trap81() { NF420TrapHit("??_ECCombatAction_FallStunned@@UAEPAXI@Z"); }
#pragma comment(linker, "/alternatename:??_ECCombatAction_FallStunned@@UAEPAXI@Z=_NF420Trap81")
extern "C" void __cdecl NF420Trap82() { NF420TrapHit("??1CCombatActionBase@@UAE@XZ"); }
#pragma comment(linker, "/alternatename:??1CCombatActionBase@@UAE@XZ=_NF420Trap82")
int main()
{
    static double raw[0x118 / 8]; CThingCreatureBase owner; CThingCreatureBase other;
    CCharString empty("", -1); empty.PStringData = 0;                          // a null-data (empty) name
    new (raw) CCombatAction_FallStunned(owner, 0, empty);
    bool ok = strcmp(g_anim, "RESPONSE_GENERIC_HIT_BACK_KNOCKDOWN") == 0 && g_target == &owner && g_code == 250;
    CCharString given("RESPONSE_CUSTOM", -1);
    new (raw) CCombatAction_FallStunned(owner, &other, given);
    ok = ok && strcmp(g_anim, "RESPONSE_CUSTOM") == 0 && g_target == &other && !g_bad;
    if (ok) printf("008eda90_TEST PASS\n");
    else printf("FAIL anim=%s code=%ld bad=%d\n", g_anim, g_code, g_bad);
    return ok ? 0 : 1;
}

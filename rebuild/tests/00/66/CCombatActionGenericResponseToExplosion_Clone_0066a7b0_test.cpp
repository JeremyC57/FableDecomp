// Behaviour test for 0x0066A7B0 CCombatAction_GenericResponseToExplosion::Clone (NF425): links the row object; operator new and the callees of the copy constructor are defined here and
// record their arguments: one allocation of 0x138 bytes, one copy construction into that block from `*this` with all members, the block returned;
// and 0 with no construction when the allocation fails.
// Ported (NF427 round 2, 2026-11-25): no class body is defined here; the classes come from the shared headers (the row's
//   prelude below, verbatim, plus engine/CCombatAction_GenericResponseToExplosion.h). Removed local bodies: CCombatAction_GenericResponseToExplosion. The members the test supplies (??0CCombatAction_GenericResponseToExplosion@@QAE@ABV0@@Z) and the row's CCombatAction_GenericResponseToExplosion::Clone are
//   reached through extern "C" __fastcall stand-ins mapped by /alternatename (ecx = this, edx unused, stack arguments
//   popped by the callee: the __thiscall frame); sizes and offsets are the retail literals of the original test.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_MAZE_DEFENSIVE_MELEE_PASS27
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CCombatAction_GenericResponseToExplosion.h"
#include <stdio.h>
#include <stddef.h>

class CCreatureActionBase;

static unsigned int g_size = 0;
static int g_news = 0, g_ctors = 0, g_fail = 0;
static const void* g_this = 0;
static const void* g_other = 0;
static long g_block[0x138 / 4 + 4];
void* operator new(size_t n) { g_size = (unsigned int)n; ++g_news; return g_fail ? 0 : (void*)g_block; }
// The row object holds the compiler's copy constructor 0x0066A7E0 now, so Clone runs it. Recorded here are the functions it calls: the copy constructor of the base
// and the two calls that copy the pointer PExplosion (+0x114).
extern "C" void* __fastcall nf427_base_copy(void* self, int edx_unused, const void* other) { g_this = self; g_other = other; ++g_ctors; return self; }   // CCombatActionBase(const CCombatActionBase&)
#pragma comment(linker, "/alternatename:??0CCombatActionBase@@QAE@ABV0@@Z=@nf427_base_copy@12")
static const void* g_get = 0; static void* g_setThis = 0; static void* g_setItem = 0; static long g_item;
extern "C" void* __fastcall nf427_ptr_ctor(void* self) { return self; }   // CBaseIntelligentPointer()
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@nf427_ptr_ctor@4")
extern "C" void* __fastcall nf427_ptr_get(const void* self) { g_get = self; return &g_item; }   // CBaseIntelligentPointer::GetPItem() const
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@nf427_ptr_get@4")
extern "C" void __fastcall nf427_ptr_set(void* self, int edx_unused, void* item) { g_setThis = self; g_setItem = item; }   // CBaseIntelligentPointer::SetPItem(CBaseObject*)
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@nf427_ptr_set@12")
// The object also holds other functions and the whole class table; none of their callees may run here.
#include <stdlib.h>
extern "C" void __cdecl NF420TrapHit(const char* sym) { printf("FAIL unexpected call %s\n", sym); exit(3); }
extern "C" void __cdecl NF420Trap0() { NF420TrapHit("??0CCharString@@QAE@PBDJ@Z"); }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_NF420Trap0")
extern "C" void __cdecl NF420Trap1() { NF420TrapHit("??1CBaseIntelligentPointer@@UAE@XZ"); }
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=_NF420Trap1")
extern "C" void __cdecl NF420Trap2() { NF420TrapHit("??1CCombatActionBase@@UAE@XZ"); }
#pragma comment(linker, "/alternatename:??1CCombatActionBase@@UAE@XZ=_NF420Trap2")
extern "C" void __cdecl NF420Trap3() { NF420TrapHit("?find@?$_Rb_tree@KU?$pair@$$CBKJ@std@@U?$_Select1st@U?$pair@$$CBKJ@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKJ@std@@@2@@std@@QBE?AU?$_Rb_tree_iterator@U?$pair@$$CBKJ@std@@U?$_Const_traits@U?$pair@$$CBKJ@std@@@2@@2@ABK@Z"); }
#pragma comment(linker, "/alternatename:?find@?$_Rb_tree@KU?$pair@$$CBKJ@std@@U?$_Select1st@U?$pair@$$CBKJ@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKJ@std@@@2@@std@@QBE?AU?$_Rb_tree_iterator@U?$pair@$$CBKJ@std@@U?$_Const_traits@U?$pair@$$CBKJ@std@@@2@@2@ABK@Z=_NF420Trap3")
extern "C" void __cdecl NF420Trap4() { NF420TrapHit("?NullChar@CCharString@@1DB"); }
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_NF420Trap4")
extern "C" void __cdecl NF420Trap5() { NF420TrapHit("??_G?$CIntelligentPointer@VCThing@@@@UAEPAXI@Z"); }
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThing@@@@UAEPAXI@Z=_NF420Trap5")
extern "C" void __cdecl NF420Trap6() { NF420TrapHit("?GetDamageMultiplier@CCombatActionBase@@UBEMXZ"); }
#pragma comment(linker, "/alternatename:?GetDamageMultiplier@CCombatActionBase@@UBEMXZ=_NF420Trap6")
extern "C" void __cdecl NF420Trap7() { NF420TrapHit("?GetIsToFaceTargetMinDist@CCombatActionBase@@UBEMXZ"); }
#pragma comment(linker, "/alternatename:?GetIsToFaceTargetMinDist@CCombatActionBase@@UBEMXZ=_NF420Trap7")
extern "C" void __cdecl NF420Trap8() { NF420TrapHit("?GetIsToFaceTargetCone@CCombatActionBase@@UBEMXZ"); }
#pragma comment(linker, "/alternatename:?GetIsToFaceTargetCone@CCombatActionBase@@UBEMXZ=_NF420Trap8")
extern "C" void __cdecl NF420Trap9() { NF420TrapHit("?IsToHitProneThings@CCombatActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsToHitProneThings@CCombatActionBase@@UBE_NXZ=_NF420Trap9")
extern "C" void __cdecl NF420Trap10() { NF420TrapHit("?IsToPerformActionOnStrike@CCombatActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsToPerformActionOnStrike@CCombatActionBase@@UBE_NXZ=_NF420Trap10")
extern "C" void __cdecl NF420Trap11() { NF420TrapHit("?GetActionMovementVector@CCombatActionBase@@UBE?AVC3DVector@@XZ"); }
#pragma comment(linker, "/alternatename:?GetActionMovementVector@CCombatActionBase@@UBE?AVC3DVector@@XZ=_NF420Trap11")
extern "C" void __cdecl NF420Trap12() { NF420TrapHit("?IsToFaceTargetAtStart@CCombatActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsToFaceTargetAtStart@CCombatActionBase@@UBE_NXZ=_NF420Trap12")
extern "C" void __cdecl NF420Trap13() { NF420TrapHit("?IsToFaceTarget@CCombatActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsToFaceTarget@CCombatActionBase@@UBE_NXZ=_NF420Trap13")
extern "C" void __cdecl NF420Trap14() { NF420TrapHit("?IsToAlignWithGroundNormal@CCombatActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsToAlignWithGroundNormal@CCombatActionBase@@UBE_NXZ=_NF420Trap14")
extern "C" void __cdecl NF420Trap15() { NF420TrapHit("?IsToUseRotationInAnimation@CCombatActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsToUseRotationInAnimation@CCombatActionBase@@UBE_NXZ=_NF420Trap15")
extern "C" void __cdecl NF420Trap16() { NF420TrapHit("?GetNextPos@CCombatActionBase@@UBE?AVC3DVector@@XZ"); }
#pragma comment(linker, "/alternatename:?GetNextPos@CCombatActionBase@@UBE?AVC3DVector@@XZ=_NF420Trap16")
extern "C" void __cdecl NF420Trap17() { NF420TrapHit("?WaitForMeshToLoad@CCreatureActionBase@@MBE_NXZ"); }
#pragma comment(linker, "/alternatename:?WaitForMeshToLoad@CCreatureActionBase@@MBE_NXZ=_NF420Trap17")
extern "C" void __cdecl NF420Trap18() { NF420TrapHit("?OnAnimationLoaded@CCombatActionBase@@MAEXXZ"); }
#pragma comment(linker, "/alternatename:?OnAnimationLoaded@CCombatActionBase@@MAEXXZ=_NF420Trap18")
extern "C" void __cdecl NF420Trap19() { NF420TrapHit("?CanAnimationTransitionOut@CCreatureActionBase@@MBE_NXZ"); }
#pragma comment(linker, "/alternatename:?CanAnimationTransitionOut@CCreatureActionBase@@MBE_NXZ=_NF420Trap19")
extern "C" void __cdecl NF420Trap20() { NF420TrapHit("?AllowsCombinationAnims@CCombatActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?AllowsCombinationAnims@CCombatActionBase@@UBE_NXZ=_NF420Trap20")
extern "C" void __cdecl NF420Trap21() { NF420TrapHit("?OverrideFaceWithDefault@CCreatureActionBase@@MBE_NXZ"); }
#pragma comment(linker, "/alternatename:?OverrideFaceWithDefault@CCreatureActionBase@@MBE_NXZ=_NF420Trap21")
extern "C" void __cdecl NF420Trap22() { NF420TrapHit("?GetActionStartRunningTimeSeconds@CCreatureActionBase@@MBEMXZ"); }
#pragma comment(linker, "/alternatename:?GetActionStartRunningTimeSeconds@CCreatureActionBase@@MBEMXZ=_NF420Trap22")
extern "C" void __cdecl NF420Trap23() { NF420TrapHit("?GetActionSpeedParameter@CCreatureActionBase@@MBEMXZ"); }
#pragma comment(linker, "/alternatename:?GetActionSpeedParameter@CCreatureActionBase@@MBEMXZ=_NF420Trap23")
extern "C" void __cdecl NF420Trap24() { NF420TrapHit("?GetFrameUpdateTime@CCombatActionBase@@UBEMXZ"); }
#pragma comment(linker, "/alternatename:?GetFrameUpdateTime@CCombatActionBase@@UBEMXZ=_NF420Trap24")
extern "C" void __cdecl NF420Trap25() { NF420TrapHit("?InitialiseActionMovement@CCombatActionBase@@MAEXXZ"); }
#pragma comment(linker, "/alternatename:?InitialiseActionMovement@CCombatActionBase@@MAEXXZ=_NF420Trap25")
extern "C" void __cdecl NF420Trap26() { NF420TrapHit("?UpdateActionMoveToPos@CCombatActionBase@@MAEXXZ"); }
#pragma comment(linker, "/alternatename:?UpdateActionMoveToPos@CCombatActionBase@@MAEXXZ=_NF420Trap26")
extern "C" void __cdecl NF420Trap27() { NF420TrapHit("?IsMovementUsingPhysics@CCombatActionBase@@MBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsMovementUsingPhysics@CCombatActionBase@@MBE_NXZ=_NF420Trap27")
extern "C" void __cdecl NF420Trap28() { NF420TrapHit("?IsUsingForcedMovement@CCreatureActionBase@@MBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsUsingForcedMovement@CCreatureActionBase@@MBE_NXZ=_NF420Trap28")
extern "C" void __cdecl NF420Trap29() { NF420TrapHit("?FrameUpdate@CCombatActionBase@@UAEXXZ"); }
#pragma comment(linker, "/alternatename:?FrameUpdate@CCombatActionBase@@UAEXXZ=_NF420Trap29")
extern "C" void __cdecl NF420Trap30() { NF420TrapHit("?PreventSneaking@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?PreventSneaking@CCreatureActionBase@@UBE_NXZ=_NF420Trap30")
extern "C" void __cdecl NF420Trap31() { NF420TrapHit("?IsDecapitatingAttack@CCombatActionBase@@MBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsDecapitatingAttack@CCombatActionBase@@MBE_NXZ=_NF420Trap31")
extern "C" void __cdecl NF420Trap32() { NF420TrapHit("?UpdateActionRunningTime@CCombatActionBase@@UAEXXZ"); }
#pragma comment(linker, "/alternatename:?UpdateActionRunningTime@CCombatActionBase@@UAEXXZ=_NF420Trap32")
extern "C" void __cdecl NF420Trap33() { NF420TrapHit("?OnFollowUpActionFailedToAdd@CCreatureActionBase@@UAEXXZ"); }
#pragma comment(linker, "/alternatename:?OnFollowUpActionFailedToAdd@CCreatureActionBase@@UAEXXZ=_NF420Trap33")
extern "C" void __cdecl NF420Trap34() { NF420TrapHit("?OnBlowBlocked@CCombatActionBase@@UAEX_N@Z"); }
#pragma comment(linker, "/alternatename:?OnBlowBlocked@CCombatActionBase@@UAEX_N@Z=_NF420Trap34")
extern "C" void __cdecl NF420Trap35() { NF420TrapHit("?IsPreventingLookTurning@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsPreventingLookTurning@CCreatureActionBase@@UBE_NXZ=_NF420Trap35")
extern "C" void __cdecl NF420Trap36() { NF420TrapHit("?IsPreventingNormalMovement@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsPreventingNormalMovement@CCreatureActionBase@@UBE_NXZ=_NF420Trap36")
extern "C" void __cdecl NF420Trap37() { NF420TrapHit("?IsPlayHitResponse@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsPlayHitResponse@CCreatureActionBase@@UBE_NXZ=_NF420Trap37")
extern "C" void __cdecl NF420Trap38() { NF420TrapHit("?IsAbleToBeAttacked@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsAbleToBeAttacked@CCreatureActionBase@@UBE_NXZ=_NF420Trap38")
extern "C" void __cdecl NF420Trap39() { NF420TrapHit("?IsToCauseRecoil@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsToCauseRecoil@CCreatureActionBase@@UBE_NXZ=_NF420Trap39")
extern "C" void __cdecl NF420Trap40() { NF420TrapHit("?IsToEvadeAllHits@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsToEvadeAllHits@CCreatureActionBase@@UBE_NXZ=_NF420Trap40")
extern "C" void __cdecl NF420Trap41() { NF420TrapHit("?GetTotalTimeSeconds@CCombatActionBase@@UBEMXZ"); }
#pragma comment(linker, "/alternatename:?GetTotalTimeSeconds@CCombatActionBase@@UBEMXZ=_NF420Trap41")
extern "C" void __cdecl NF420Trap42() { NF420TrapHit("?GetWeaponTrailUsedInStrikeAction@CCombatActionBase@@MBEPAVCTCWeaponTrail@@AAJ@Z"); }
#pragma comment(linker, "/alternatename:?GetWeaponTrailUsedInStrikeAction@CCombatActionBase@@MBEPAVCTCWeaponTrail@@AAJ@Z=_NF420Trap42")
extern "C" void __cdecl NF420Trap43() { NF420TrapHit("?SetHitPosition@CCreatureActionBase@@UAEXVC3DVector@@@Z"); }
#pragma comment(linker, "/alternatename:?SetHitPosition@CCreatureActionBase@@UAEXVC3DVector@@@Z=_NF420Trap43")
extern "C" void __cdecl NF420Trap44() { NF420TrapHit("?SetHitDirection@CCreatureActionBase@@UAEXVC3DVector@@@Z"); }
#pragma comment(linker, "/alternatename:?SetHitDirection@CCreatureActionBase@@UAEXVC3DVector@@@Z=_NF420Trap44")
extern "C" void __cdecl NF420Trap45() { NF420TrapHit("?SetHitter@CCreatureActionBase@@UAEXABVCThing@@@Z"); }
#pragma comment(linker, "/alternatename:?SetHitter@CCreatureActionBase@@UAEXABVCThing@@@Z=_NF420Trap45")
extern "C" void __cdecl NF420Trap46() { NF420TrapHit("?IsPreventingQuickAccessItemUsage@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsPreventingQuickAccessItemUsage@CCreatureActionBase@@UBE_NXZ=_NF420Trap46")
extern "C" void __cdecl NF420Trap47() { NF420TrapHit("?IsAllowingAnimationMovementToMoveSpeakAndWaitCameras@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsAllowingAnimationMovementToMoveSpeakAndWaitCameras@CCreatureActionBase@@UBE_NXZ=_NF420Trap47")
extern "C" void __cdecl NF420Trap48() { NF420TrapHit("?IsToReplaceItemIfRemoved@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsToReplaceItemIfRemoved@CCreatureActionBase@@UBE_NXZ=_NF420Trap48")
extern "C" void __cdecl NF420Trap49() { NF420TrapHit("?IsToHaveEmptyHands@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsToHaveEmptyHands@CCreatureActionBase@@UBE_NXZ=_NF420Trap49")
extern "C" void __cdecl NF420Trap50() { NF420TrapHit("?IsClearingMovementVector@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsClearingMovementVector@CCreatureActionBase@@UBE_NXZ=_NF420Trap50")
extern "C" void __cdecl NF420Trap51() { NF420TrapHit("?IsAlwaysUseAnimationMovement@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsAlwaysUseAnimationMovement@CCreatureActionBase@@UBE_NXZ=_NF420Trap51")
extern "C" void __cdecl NF420Trap52() { NF420TrapHit("?IsAlwaysPhysicsPushableBySelfAvoidance@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsAlwaysPhysicsPushableBySelfAvoidance@CCreatureActionBase@@UBE_NXZ=_NF420Trap52")
extern "C" void __cdecl NF420Trap53() { NF420TrapHit("?IsPhysicsPushableByHero@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsPhysicsPushableByHero@CCreatureActionBase@@UBE_NXZ=_NF420Trap53")
extern "C" void __cdecl NF420Trap54() { NF420TrapHit("?IsAffectedByHeroStats@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsAffectedByHeroStats@CCreatureActionBase@@UBE_NXZ=_NF420Trap54")
extern "C" void __cdecl NF420Trap55() { NF420TrapHit("?IsAffectedByHaste@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsAffectedByHaste@CCreatureActionBase@@UBE_NXZ=_NF420Trap55")
extern "C" void __cdecl NF420Trap56() { NF420TrapHit("?IsBlockable@CCombatActionBase@@MBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsBlockable@CCombatActionBase@@MBE_NXZ=_NF420Trap56")
extern "C" void __cdecl NF420Trap57() { NF420TrapHit("?IsActionReadyForInterruptionByMovement@CCombatActionBase@@UBE_NABVC3DVector@@@Z"); }
#pragma comment(linker, "/alternatename:?IsActionReadyForInterruptionByMovement@CCombatActionBase@@UBE_NABVC3DVector@@@Z=_NF420Trap57")
extern "C" void __cdecl NF420Trap58() { NF420TrapHit("?IsActionReadyForInterruption@CCombatActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsActionReadyForInterruption@CCombatActionBase@@UBE_NXZ=_NF420Trap58")
extern "C" void __cdecl NF420Trap59() { NF420TrapHit("?IsQueuable@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsQueuable@CCreatureActionBase@@UBE_NXZ=_NF420Trap59")
extern "C" void __cdecl NF420Trap60() { NF420TrapHit("?OnFrameUpdate@CCreatureActionBase@@UAEXM@Z"); }
#pragma comment(linker, "/alternatename:?OnFrameUpdate@CCreatureActionBase@@UAEXM@Z=_NF420Trap60")
extern "C" void __cdecl NF420Trap61() { NF420TrapHit("?GetStrikeEventHelperName@CCombatActionBase@@UBE?AVCCharString@@XZ"); }
#pragma comment(linker, "/alternatename:?GetStrikeEventHelperName@CCombatActionBase@@UBE?AVCCharString@@XZ=_NF420Trap61")
extern "C" void __cdecl NF420Trap62() { NF420TrapHit("?IsActionWithStrikeEventHelperName@CCombatActionBase@@MBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsActionWithStrikeEventHelperName@CCombatActionBase@@MBE_NXZ=_NF420Trap62")
extern "C" void __cdecl NF420Trap63() { NF420TrapHit("?IsMeleeFlourish@CCombatActionBase@@MBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsMeleeFlourish@CCombatActionBase@@MBE_NXZ=_NF420Trap63")
extern "C" void __cdecl NF420Trap64() { NF420TrapHit("?IsBlockCounter@CCombatActionBase@@MBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsBlockCounter@CCombatActionBase@@MBE_NXZ=_NF420Trap64")
extern "C" void __cdecl NF420Trap65() { NF420TrapHit("?IsKnockdownStrike@CCombatActionBase@@MBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsKnockdownStrike@CCombatActionBase@@MBE_NXZ=_NF420Trap65")
extern "C" void __cdecl NF420Trap66() { NF420TrapHit("?IsVitalStrike@CCombatActionBase@@MBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsVitalStrike@CCombatActionBase@@MBE_NXZ=_NF420Trap66")
extern "C" void __cdecl NF420Trap67() { NF420TrapHit("?IsStrikeEventFinishedBeingActive@CCombatActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsStrikeEventFinishedBeingActive@CCombatActionBase@@UBE_NXZ=_NF420Trap67")
extern "C" void __cdecl NF420Trap68() { NF420TrapHit("?IsPartOfComboChain@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsPartOfComboChain@CCreatureActionBase@@UBE_NXZ=_NF420Trap68")
extern "C" void __cdecl NF420Trap69() { NF420TrapHit("?IsStrikeAction@CCombatActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsStrikeAction@CCombatActionBase@@UBE_NXZ=_NF420Trap69")
extern "C" void __cdecl NF420Trap70() { NF420TrapHit("?IsStrikeEventActive@CCombatActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsStrikeEventActive@CCombatActionBase@@UBE_NXZ=_NF420Trap70")
extern "C" void __cdecl NF420Trap71() { NF420TrapHit("?IsStrikeEvent@CCombatActionBase@@UBE_NJ@Z"); }
#pragma comment(linker, "/alternatename:?IsStrikeEvent@CCombatActionBase@@UBE_NJ@Z=_NF420Trap71")
extern "C" void __cdecl NF420Trap72() { NF420TrapHit("?Initialise@CCombatAction_GenericResponseToExplosion@@UAEXXZ"); }
#pragma comment(linker, "/alternatename:?Initialise@CCombatAction_GenericResponseToExplosion@@UAEXXZ=_NF420Trap72")
extern "C" void __cdecl NF420Trap73() { NF420TrapHit("?GetAnimExtraFlags@CCombatActionBase@@UBEKXZ"); }
#pragma comment(linker, "/alternatename:?GetAnimExtraFlags@CCombatActionBase@@UBEKXZ=_NF420Trap73")
extern "C" void __cdecl NF420Trap74() { NF420TrapHit("?GetAnimationTransitionOutTime@CCreatureActionBase@@UBEJXZ"); }
#pragma comment(linker, "/alternatename:?GetAnimationTransitionOutTime@CCreatureActionBase@@UBEJXZ=_NF420Trap74")
extern "C" void __cdecl NF420Trap75() { NF420TrapHit("?GetAnimationTransitionInTime@CCombatActionBase@@UBEJXZ"); }
#pragma comment(linker, "/alternatename:?GetAnimationTransitionInTime@CCombatActionBase@@UBEJXZ=_NF420Trap75")
extern "C" void __cdecl NF420Trap76() { NF420TrapHit("?GetAnimationIndex@CCombatActionBase@@UBEJXZ"); }
#pragma comment(linker, "/alternatename:?GetAnimationIndex@CCombatActionBase@@UBEJXZ=_NF420Trap76")
extern "C" void __cdecl NF420Trap77() { NF420TrapHit("?GetAnimDelayTime@CCombatActionBase@@UBEJXZ"); }
#pragma comment(linker, "/alternatename:?GetAnimDelayTime@CCombatActionBase@@UBEJXZ=_NF420Trap77")
extern "C" void __cdecl NF420Trap78() { NF420TrapHit("?IsPlayingAnimation@CCreatureActionBase@@UBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsPlayingAnimation@CCreatureActionBase@@UBE_NXZ=_NF420Trap78")
extern "C" void __cdecl NF420Trap79() { NF420TrapHit("?FinishAction@CCombatAction_GenericResponseToExplosion@@UAEXXZ"); }
#pragma comment(linker, "/alternatename:?FinishAction@CCombatAction_GenericResponseToExplosion@@UAEXXZ=_NF420Trap79")
extern "C" void __cdecl NF420Trap80() { NF420TrapHit("?PerformAction@CCombatActionBase@@UAEXXZ"); }
#pragma comment(linker, "/alternatename:?PerformAction@CCombatActionBase@@UAEXXZ=_NF420Trap80")
extern "C" void __cdecl NF420Trap81() { NF420TrapHit("?EditUpdate@CCreatureActionBase@@UAEXM@Z"); }
#pragma comment(linker, "/alternatename:?EditUpdate@CCreatureActionBase@@UAEXM@Z=_NF420Trap81")
extern "C" void __cdecl NF420Trap82() { NF420TrapHit("?Validate@CBaseObject@@UBEXXZ"); }
#pragma comment(linker, "/alternatename:?Validate@CBaseObject@@UBEXXZ=_NF420Trap82")
extern "C" void __cdecl NF420Trap83() { NF420TrapHit("??_GCCombatAction_GenericResponseToExplosion@@UAEPAXI@Z"); }
#pragma comment(linker, "/alternatename:??_GCCombatAction_GenericResponseToExplosion@@UAEPAXI@Z=_NF420Trap83")
extern "C" void __cdecl NF420Trap84() { NF420TrapHit("??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@JABVCSoundPair@@@Z"); }
#pragma comment(linker, "/alternatename:??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@JABVCSoundPair@@@Z=_NF420Trap84")
extern "C" void __cdecl NF420Trap85() { NF420TrapHit("?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z"); }
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=_NF420Trap85")
extern "C" void __cdecl NF420Trap86() { NF420TrapHit("??1CCharString@@QAE@XZ"); }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_NF420Trap86")
extern "C" void __cdecl NF420Trap87() { NF420TrapHit("?Calc@CCRC@@SIKKPBXK@Z"); }
#pragma comment(linker, "/alternatename:?Calc@CCRC@@SIKKPBXK@Z=_NF420Trap87")
extern "C" void __cdecl NF420Trap88() { NF420TrapHit("??0CCombatAction_GenericStrikeResponse@@QAE@AAVCThingCreatureBase@@PBVCThing@@ABVC3DVector@@2@Z"); }
#pragma comment(linker, "/alternatename:??0CCombatAction_GenericStrikeResponse@@QAE@AAVCThingCreatureBase@@PBVCThing@@ABVC3DVector@@2@Z=_NF420Trap88")
extern "C" void __cdecl NF420Trap89() { NF420TrapHit("??1CCombatAction_GenericStrikeResponseKnockdown@@UAE@XZ"); }
#pragma comment(linker, "/alternatename:??1CCombatAction_GenericStrikeResponseKnockdown@@UAE@XZ=_NF420Trap89")
extern "C" void __cdecl NF420Trap90() { NF420TrapHit("??0CCombatAction_GenericStrikeResponseKnockdown@@QAE@AAVCThingCreatureBase@@PBVCThing@@ABVC3DVector@@2@Z"); }
#pragma comment(linker, "/alternatename:??0CCombatAction_GenericStrikeResponseKnockdown@@QAE@AAVCThingCreatureBase@@PBVCThing@@ABVC3DVector@@2@Z=_NF420Trap90")
extern "C" void __cdecl NF420Trap91() { NF420TrapHit("?Kill@CThing@@QAEX_N@Z"); }
#pragma comment(linker, "/alternatename:?Kill@CThing@@QAEX_N@Z=_NF420Trap91")
extern "C" void __cdecl NF420Trap92() { NF420TrapHit("??0CCombatAction_GenericResponseToDecapitation@@QAE@AAVCThingCreatureBase@@@Z"); }
#pragma comment(linker, "/alternatename:??0CCombatAction_GenericResponseToDecapitation@@QAE@AAVCThingCreatureBase@@@Z=_NF420Trap92")
extern "C" void __cdecl NF420Trap93() { NF420TrapHit("?GetHitResponseActionType@CHitLocation@NHitLocations@@QBE?AW4EActionRegisteredType@@XZ"); }
#pragma comment(linker, "/alternatename:?GetHitResponseActionType@CHitLocation@NHitLocations@@QBE?AW4EActionRegisteredType@@XZ=_NF420Trap93")
extern "C" void __cdecl NF420Trap94() { NF420TrapHit("?GetHitKnockdownActionType@CHitLocation@NHitLocations@@QBE?AW4EActionRegisteredType@@XZ"); }
#pragma comment(linker, "/alternatename:?GetHitKnockdownActionType@CHitLocation@NHitLocations@@QBE?AW4EActionRegisteredType@@XZ=_NF420Trap94")
extern "C" void __cdecl NF420Trap95() { NF420TrapHit("?SetCurrentAction@CThingCreatureBase@@QAE_NABVCCreatureActionBase@@@Z"); }
#pragma comment(linker, "/alternatename:?SetCurrentAction@CThingCreatureBase@@QAE_NABVCCreatureActionBase@@@Z=_NF420Trap95")
extern "C" void __cdecl NF420Trap96() { NF420TrapHit("?GetPActionFromEnum@CCreatureActionBase@@SI?AV?$CCountedPointer@VCCreatureActionBase@@@@W4EActionRegisteredType@@AAVCThingCreatureBase@@@Z"); }
#pragma comment(linker, "/alternatename:?GetPActionFromEnum@CCreatureActionBase@@SI?AV?$CCountedPointer@VCCreatureActionBase@@@@W4EActionRegisteredType@@AAVCThingCreatureBase@@@Z=_NF420Trap96")
extern "C" void __cdecl NF420Trap97() { NF420TrapHit("?GetHitKnockdownDeathActionType@CHitLocation@NHitLocations@@QBE?AW4EActionRegisteredType@@XZ"); }
#pragma comment(linker, "/alternatename:?GetHitKnockdownDeathActionType@CHitLocation@NHitLocations@@QBE?AW4EActionRegisteredType@@XZ=_NF420Trap97")
extern "C" void __cdecl NF420Trap98() { NF420TrapHit("??0CCombatAction_GenericResponseToDrain@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z"); }
#pragma comment(linker, "/alternatename:??0CCombatAction_GenericResponseToDrain@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z=_NF420Trap98")
extern "C" void __cdecl NF420Trap99() { NF420TrapHit("?GetCurrentMode@CTCCreatureModeManager@@QBEAAVCModeBase@1@XZ"); }
#pragma comment(linker, "/alternatename:?GetCurrentMode@CTCCreatureModeManager@@QBEAAVCModeBase@1@XZ=_NF420Trap99")
extern "C" void __cdecl NF420Trap100() { NF420TrapHit("?IsDrainStrike@CHitParameters@@QBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsDrainStrike@CHitParameters@@QBE_NXZ=_NF420Trap100")
extern "C" void __cdecl NF420Trap101() { NF420TrapHit("?IsExplosionStrike@CHitParameters@@QBE_NXZ"); }
#pragma comment(linker, "/alternatename:?IsExplosionStrike@CHitParameters@@QBE_NXZ=_NF420Trap101")
extern "C" void __cdecl NF420Trap102() { NF420TrapHit("?DELTA_NOTIONAL_ZERO@@3MB"); }
#pragma comment(linker, "/alternatename:?DELTA_NOTIONAL_ZERO@@3MB=_NF420Trap102")
extern "C" void __cdecl NF420Trap103() { NF420TrapHit("?GetPos@CThing@@QBEABVC3DVector@@XZ"); }
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=_NF420Trap103")
extern "C" void __cdecl NF420Trap104() { NF420TrapHit("?IsPlayGetHitResponse@CHitParameters@@QBE_NPBVCThing@@@Z"); }
#pragma comment(linker, "/alternatename:?IsPlayGetHitResponse@CHitParameters@@QBE_NPBVCThing@@@Z=_NF420Trap104")

static long g_src[0x138 / 4 + 4];

extern "C" CCreatureActionBase* __fastcall nf427_clone(const void* self);   // the row's CCombatAction_GenericResponseToExplosion::Clone
#pragma comment(linker, "/alternatename:@nf427_clone@4=?Clone@CCombatAction_GenericResponseToExplosion@@EBEPAVCCreatureActionBase@@XZ")

int main(void)
{
    for (int i = 0; i < 0x138 / 4 + 4; ++i) g_src[i] = 0;
    for (int j = 0x11c / 4; j < 0x134 / 4; ++j) g_src[j] = 0x3f800000 + j;   // PointOfHit, HitDir
    ((char*)g_src)[0x134] = 1;                                              // FlipFacing
    for (int k = 0; k < 0x138 / 4 + 4; ++k) g_block[k] = 0;
    const void* src = g_src;
    CCreatureActionBase* r = nf427_clone(src);
    int ok = r == (CCreatureActionBase*)(void*)g_block && g_news == 1 && g_size == 0x138 && g_ctors == 1 && g_this == (void*)g_block && g_other == (const void*)g_src;
    ok = ok && g_get == (const void*)((char*)g_src + 0x114) && g_setThis == (void*)((char*)g_block + 0x114) && g_setItem == (void*)&g_item;
    for (int m = 0x11c / 4; m < 0x134 / 4; ++m) ok = ok && g_block[m] == 0x3f800000 + m;
    ok = ok && ((char*)g_block)[0x134] == 1;
    g_fail = 1;
    r = nf427_clone(src);
    ok = ok && r == 0 && g_news == 2 && g_ctors == 1;
    if (!ok) {
        printf("0066a7b0_TEST FAIL news=%d ctors=%d size=%u\n", g_news, g_ctors, g_size);
        return 1;
    }
    printf("0066a7b0_TEST PASS\n");
    return 0;
}

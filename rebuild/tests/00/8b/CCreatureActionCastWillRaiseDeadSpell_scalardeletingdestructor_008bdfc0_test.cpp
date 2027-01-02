// Behaviour test for 0x008BDFC0 CCreatureAction_CastWillRaiseDeadSpell::`scalar deleting destructor'(unsigned int flags). It runs the row's own object.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#pragma comment(linker, "/alternatename:@target@12=??_GCCreatureAction_CastWillRaiseDeadSpell@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:_own_table=??_7CCreatureAction_CastWillRaiseDeadSpell@@6B@")
#pragma comment(linker, "/alternatename:_own_delete=??_GCCreatureAction_CastWillRaiseDeadSpell@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:??1CCombatActionBase@@UAE@XZ=@dtor_a@4")
// Every other function the object names must not be called.
extern "C" void not_called() { std::printf("unexpected call\n"); std::exit(9); }
#pragma comment(linker, "/alternatename:??0CCombatActionBase@@QAE@ABV0@@Z=_not_called")
#pragma comment(linker, "/alternatename:??_ECCreatureAction_CastWillRaiseDeadSpell@@UAEPAXI@Z=_not_called")
#pragma comment(linker, "/alternatename:?AllowsCombinationAnims@CCombatActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?CanAnimationTransitionOut@CCreatureActionBase@@MBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?EditUpdate@CCreatureActionBase@@UAEXM@Z=_not_called")
#pragma comment(linker, "/alternatename:?FinishAction@CCombatActionBase@@MAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?FrameUpdate@CCombatActionBase@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?GetActionMovementVector@CCombatActionBase@@UBE?AVC3DVector@@XZ=_not_called")
#pragma comment(linker, "/alternatename:?GetActionSpeedParameter@CCreatureActionBase@@MBEMXZ=_not_called")
#pragma comment(linker, "/alternatename:?GetActionStartRunningTimeSeconds@CCreatureActionBase@@MBEMXZ=_not_called")
#pragma comment(linker, "/alternatename:?GetAnimDelayTime@CCombatActionBase@@UBEJXZ=_not_called")
#pragma comment(linker, "/alternatename:?GetAnimExtraFlags@CCombatActionBase@@UBEKXZ=_not_called")
#pragma comment(linker, "/alternatename:?GetAnimationIndex@CCombatActionBase@@UBEJXZ=_not_called")
#pragma comment(linker, "/alternatename:?GetAnimationTransitionInTime@CCombatActionBase@@UBEJXZ=_not_called")
#pragma comment(linker, "/alternatename:?GetAnimationTransitionOutTime@CCreatureActionBase@@UBEJXZ=_not_called")
#pragma comment(linker, "/alternatename:?GetDamageMultiplier@CCombatActionBase@@UBEMXZ=_not_called")
#pragma comment(linker, "/alternatename:?GetFrameUpdateTime@CCombatActionBase@@UBEMXZ=_not_called")
#pragma comment(linker, "/alternatename:?GetIsToFaceTargetCone@CCombatActionBase@@UBEMXZ=_not_called")
#pragma comment(linker, "/alternatename:?GetIsToFaceTargetMinDist@CCombatActionBase@@UBEMXZ=_not_called")
#pragma comment(linker, "/alternatename:?GetNextPos@CCombatActionBase@@UBE?AVC3DVector@@XZ=_not_called")
#pragma comment(linker, "/alternatename:?GetStrikeEventHelperName@CCombatActionBase@@UBE?AVCCharString@@XZ=_not_called")
#pragma comment(linker, "/alternatename:?GetTotalTimeSeconds@CCombatActionBase@@UBEMXZ=_not_called")
#pragma comment(linker, "/alternatename:?GetWeaponTrailUsedInStrikeAction@CCombatActionBase@@MBEPAVCTCWeaponTrail@@AAJ@Z=_not_called")
#pragma comment(linker, "/alternatename:?Initialise@CCombatActionBase@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?InitialiseActionMovement@CCombatActionBase@@MAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsAbleToBeAttacked@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsActionReadyForInterruption@CCombatActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsActionReadyForInterruptionByMovement@CCombatActionBase@@UBE_NABVC3DVector@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?IsActionWithStrikeEventHelperName@CCombatActionBase@@MBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsAffectedByHaste@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsAffectedByHeroStats@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsAllowingAnimationMovementToMoveSpeakAndWaitCameras@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsAlwaysPhysicsPushableBySelfAvoidance@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsAlwaysUseAnimationMovement@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsBlockCounter@CCombatActionBase@@MBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsBlockable@CCombatActionBase@@MBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsClearingMovementVector@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsDecapitatingAttack@CCombatActionBase@@MBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsKnockdownStrike@CCombatActionBase@@MBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsMeleeFlourish@CCombatActionBase@@MBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsMovementUsingPhysics@CCombatActionBase@@MBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsOverrideableByActionOfSamePriority@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsPartOfComboChain@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsPhysicsPushableByHero@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsPlayHitResponse@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsPlayingAnimation@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsPreventingLookTurning@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsPreventingNormalMovement@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsPreventingQuickAccessItemUsage@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsQueuable@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsStrikeAction@CCombatActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsStrikeEvent@CCombatActionBase@@UBE_NJ@Z=_not_called")
#pragma comment(linker, "/alternatename:?IsStrikeEventActive@CCombatActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsStrikeEventFinishedBeingActive@CCombatActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsToAlignWithGroundNormal@CCombatActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsToCauseRecoil@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsToEvadeAllHits@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsToFaceTarget@CCombatActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsToFaceTargetAtStart@CCombatActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsToHaveEmptyHands@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsToHitProneThings@CCombatActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsToPerformActionOnStrike@CCombatActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsToReplaceItemIfRemoved@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsToUseRotationInAnimation@CCombatActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsUsingAnimationMovement@CCombatActionBase@@MBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsUsingForcedMovement@CCreatureActionBase@@MBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsVitalStrike@CCombatActionBase@@MBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?OnAnimationLoaded@CCombatActionBase@@MAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?OnBlowBlocked@CCombatActionBase@@UAEX_N@Z=_not_called")
#pragma comment(linker, "/alternatename:?OnFollowUpActionFailedToAdd@CCreatureActionBase@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?OnFrameUpdate@CCreatureActionBase@@UAEXM@Z=_not_called")
#pragma comment(linker, "/alternatename:?OverrideFaceWithDefault@CCreatureActionBase@@MBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?PerformAction@CCreatureAction_CastWillRaiseDeadSpell@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?PreventSneaking@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?SetHitDirection@CCreatureActionBase@@UAEXVC3DVector@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?SetHitPosition@CCreatureActionBase@@UAEXVC3DVector@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?SetHitter@CCreatureActionBase@@UAEXABVCThing@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?UpdateActionMoveToPos@CCombatActionBase@@MAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?UpdateActionRunningTime@CCombatActionBase@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?Validate@CBaseObject@@UBEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?WaitForMeshToLoad@CCreatureActionBase@@MBE_NXZ=_not_called")
void* operator new(unsigned int) { not_called(); return 0; }
static struct Call { char who; void* self; } gCalls[8]; static int gN;
static void note(char who, void* self) { if (gN < 8) { gCalls[gN].who = who; gCalls[gN].self = self; } ++gN; }
extern "C" void __fastcall dtor_a(void* self) { note('a', self); }        // ??1CCombatActionBase@@UAE@XZ
void operator delete(void* p) { note('f', p); }
extern "C" void* own_table[]; extern "C" void own_delete();          // the class table in the row's object, and its deleting destructor 0x008BDFC0
extern "C" void* __fastcall target(void* self, int, unsigned int flags);
int main()
{
    // the destructors run first, each once, in the order of Fable.exe; bit 0 alone decides about the free
    static const unsigned int kFlags[] = { 0, 1, 2, 3, 0x100, 0x101, 0xFFFFFFFEu, 0xFFFFFFFFu };
    static const struct { char who; int offset; } kOrder[] = { { 'a', 0 } };
    int ok = 1; const int n = sizeof kOrder / sizeof kOrder[0];
    for (int i = 0; i < 8; ++i) {
        unsigned char obj[256], was[256];
        std::memset(obj, 0x5A + i, sizeof obj); std::memcpy(was, obj, sizeof obj);
        std::memset(gCalls, 0, sizeof gCalls); gN = 0;
        void* r = target(obj, 0x1234, kFlags[i]);
        ok &= r == obj && std::memcmp(obj, was, sizeof obj) == 0 && gN == n + (int)(kFlags[i] & 1);
        for (int k = 0; k < n; ++k) ok &= gCalls[k].who == kOrder[k].who && gCalls[k].self == obj + kOrder[k].offset;
        if (kFlags[i] & 1) ok &= gCalls[n].who == 'f' && gCalls[n].self == obj;
    }
    ok &= own_table[0] == (void*)own_delete;            // slot 0 of the class table leads to this function
    std::printf(ok ? "CLandscapeBackgroundPatch_008bdfc0_TEST PASS\n" : "008bdfc0_TEST FAIL\n");
    return ok ? 0 : 1;
}

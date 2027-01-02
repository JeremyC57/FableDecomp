// Behaviour test for 0x0096D4B0 CCreatureAction_StopEatingAtTable::`scalar deleting destructor'(unsigned int flags). It runs the row's own object.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#pragma comment(linker, "/alternatename:@target@12=??_GCCreatureAction_StopEatingAtTable@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:_own_table=??_7CCreatureAction_StopEatingAtTable@@6B@")
#pragma comment(linker, "/alternatename:_own_delete=??_GCCreatureAction_StopEatingAtTable@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:??1CCreatureActionBase@@UAE@XZ=@dtor_a@4")
// Every other function the object names must not be called.
extern "C" void not_called() { std::printf("unexpected call\n"); std::exit(9); }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_not_called")
#pragma comment(linker, "/alternatename:??0CCreatureAction_PutDownThingAtTable@@QAE@AAVCThingCreatureBase@@ABVCCharString@@W4EMode@NCreatureMode@@@Z=_not_called")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_not_called")
#pragma comment(linker, "/alternatename:??_ECCreatureAction_StopEatingAtTable@@UAEPAXI@Z=_not_called")
#pragma comment(linker, "/alternatename:?AllowsCombinationAnims@CCreatureActionBase@@MBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?CanAnimationTransitionOut@CCreatureActionBase@@MBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?Clone@CCreatureAction_StopEatingAtTable@@UBEPAVCCreatureActionBase@@XZ=_not_called")
#pragma comment(linker, "/alternatename:?EditUpdate@CCreatureActionBase@@UAEXM@Z=_not_called")
#pragma comment(linker, "/alternatename:?FinishAction@CCreatureActionBase@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?FrameUpdate@CCreatureActionBase@@MAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?GetActionSpeedParameter@CCreatureActionBase@@MBEMXZ=_not_called")
#pragma comment(linker, "/alternatename:?GetActionStartRunningTimeSeconds@CCreatureActionBase@@MBEMXZ=_not_called")
#pragma comment(linker, "/alternatename:?GetAnimDelayTime@CCreatureActionBase@@UBEJXZ=_not_called")
#pragma comment(linker, "/alternatename:?GetAnimExtraFlags@CCreatureActionBase@@UBEKXZ=_not_called")
#pragma comment(linker, "/alternatename:?GetAnimationIndex@CCreatureActionBase@@UBEJXZ=_not_called")
#pragma comment(linker, "/alternatename:?GetAnimationTransitionInTime@CCreatureActionBase@@UBEJXZ=_not_called")
#pragma comment(linker, "/alternatename:?GetAnimationTransitionOutTime@CCreatureActionBase@@UBEJXZ=_not_called")
#pragma comment(linker, "/alternatename:?GetFrameUpdateTime@CCreatureActionBase@@MBEMXZ=_not_called")
#pragma comment(linker, "/alternatename:?GetStrikeEventHelperName@CCreatureActionBase@@UBE?AVCCharString@@XZ=_not_called")
#pragma comment(linker, "/alternatename:?GetTotalTimeSeconds@CCreatureActionBase@@UBEMXZ=_not_called")
#pragma comment(linker, "/alternatename:?GetWeaponTrailUsedInStrikeAction@CCreatureActionBase@@UBEPAVCTCWeaponTrail@@AAJ@Z=_not_called")
#pragma comment(linker, "/alternatename:?Initialise@CCreatureActionBase@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?InitialiseActionMovement@CCreatureActionBase@@MAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsAbleToBeAttacked@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsActionReadyForInterruption@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsActionReadyForInterruptionByMovement@CCreatureActionBase@@UBE_NABVC3DVector@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?IsActionWithStrikeEventHelperName@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsAffectedByHaste@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsAffectedByHeroStats@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsAllowingAnimationMovementToMoveSpeakAndWaitCameras@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsAlwaysPhysicsPushableBySelfAvoidance@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsAlwaysUseAnimationMovement@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsBlockCounter@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsBlockable@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsClearingMovementVector@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsDecapitatingAttack@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsKnockdownStrike@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsMeleeFlourish@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsMovementUsingPhysics@CCreatureActionBase@@MBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsOverrideableByActionOfSamePriority@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsPartOfComboChain@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsPhysicsPushableByHero@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsPlayHitResponse@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsPlayingAnimation@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsPreventingLookTurning@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsPreventingNormalMovement@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsPreventingQuickAccessItemUsage@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsQueuable@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsStrikeAction@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsStrikeEvent@CCreatureActionBase@@UBE_NJ@Z=_not_called")
#pragma comment(linker, "/alternatename:?IsStrikeEventActive@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsStrikeEventFinishedBeingActive@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsToCauseRecoil@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsToEvadeAllHits@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsToHaveEmptyHands@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsToReplaceItemIfRemoved@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsUsingAnimationMovement@CCreatureActionBase@@MBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsUsingForcedMovement@CCreatureActionBase@@MBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsVitalStrike@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?OnAnimationLoaded@CCreatureActionBase@@MAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?OnBlowBlocked@CCreatureActionBase@@UAEX_N@Z=_not_called")
#pragma comment(linker, "/alternatename:?OnFollowUpActionFailedToAdd@CCreatureActionBase@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?OnFrameUpdate@CCreatureActionBase@@UAEXM@Z=_not_called")
#pragma comment(linker, "/alternatename:?OverrideFaceWithDefault@CCreatureActionBase@@MBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?PerformAction@CCreatureAction_PutDownThingAtTable@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?PreventSneaking@CCreatureActionBase@@UBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:?SetHitDirection@CCreatureActionBase@@UAEXVC3DVector@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?SetHitPosition@CCreatureActionBase@@UAEXVC3DVector@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?SetHitter@CCreatureActionBase@@UAEXABVCThing@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?UpdateActionMoveToPos@CCreatureActionBase@@MAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?UpdateActionRunningTime@CCreatureActionBase@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?Validate@CBaseObject@@UBEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?WaitForMeshToLoad@CCreatureActionBase@@MBE_NXZ=_not_called")
static struct Call { char who; void* self; } gCalls[8]; static int gN;
static void note(char who, void* self) { if (gN < 8) { gCalls[gN].who = who; gCalls[gN].self = self; } ++gN; }
extern "C" void __fastcall dtor_a(void* self) { note('a', self); }        // ??1CCreatureActionBase@@UAE@XZ
void operator delete(void* p) { note('f', p); }
extern "C" void* own_table[]; extern "C" void own_delete();          // the class table in the row's object, and its deleting destructor 0x0096D4B0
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
    std::printf(ok ? "CLandscapeBackgroundPatch_0096d4b0_TEST PASS\n" : "0096d4b0_TEST FAIL\n");
    return ok ? 0 : 1;
}

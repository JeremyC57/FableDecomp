// Behaviour test for 0x006F89F0: the copy constructor of CCreatureAction_SummonerFlameSlice
// It links the row's own object. Expected from the code of Fable.exe, in this order: the copy constructor of the base CCombatActionBase with both objects; the empty pointer is made at +0x114;
// the pointer at +0x114 of the source is asked for its thing, and the new pointer gets it. The class tables stand at +0 and +0x114, nothing else is written, and the new object is returned.
#include <stdio.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; if (g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void __cdecl Unused() { CHECK(!"another function of the object"); }
static unsigned int g_to[0x120 / 4], g_from[0x120 / 4]; static int g_step; static void* g_thing;
extern "C" void* __fastcall Base(void* to, int, const void* from) { CHECK(g_step++ == 0 && to == g_to && from == g_from); g_to[0] = 0x1111; return to; }
extern "C" void* __fastcall Pointer(void* pointer) { CHECK(g_step++ == 1 && pointer == g_to + 0x114 / 4); g_to[0x114 / 4] = 0x2222; g_to[0x118 / 4] = 0; return pointer; }
extern "C" void* __fastcall Get(const void* pointer) { CHECK(g_step++ == 2 && pointer == g_from + 0x114 / 4); return g_thing; }
extern "C" void __fastcall Set(void* pointer, int, void* thing) { CHECK(g_step++ == 3 && pointer == g_to + 0x114 / 4 && thing == g_thing); g_to[0x118 / 4] = (unsigned int)thing; }
void __cdecl operator delete(void*) { }
extern "C" void* __fastcall Function(void* to, int, const void* from);
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@Pointer@4")
#pragma comment(linker, "/alternatename:??0CCombatActionBase@@QAE@ABV0@@Z=@Base@12")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CCombatActionBase@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThing@@@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_GCCreatureAction_SummonerFlameSlice@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?AllowsCombinationAnims@CCombatActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?CanAnimationTransitionOut@CCreatureActionBase@@MBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?Clone@CCreatureAction_SummonerFlameSlice@@UBEPAVCCreatureActionBase@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?EditUpdate@CCreatureActionBase@@UAEXM@Z=_Unused")
#pragma comment(linker, "/alternatename:?FinishAction@CCreatureAction_SummonerFlameSlice@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?FrameUpdate@CCreatureAction_SummonerFlameSlice@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetActionMovementVector@CCombatActionBase@@UBE?AVC3DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetActionSpeedParameter@CCreatureActionBase@@MBEMXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetActionStartRunningTimeSeconds@CCreatureActionBase@@MBEMXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetAnimDelayTime@CCombatActionBase@@UBEJXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetAnimExtraFlags@CCombatActionBase@@UBEKXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetAnimationIndex@CCombatActionBase@@UBEJXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetAnimationTransitionInTime@CCombatActionBase@@UBEJXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetAnimationTransitionOutTime@CCreatureActionBase@@UBEJXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetDamageMultiplier@CCombatActionBase@@UBEMXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetFrameUpdateTime@CCombatActionBase@@UBEMXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetIsToFaceTargetCone@CCombatActionBase@@UBEMXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetIsToFaceTargetMinDist@CCombatActionBase@@UBEMXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetNextPos@CCombatActionBase@@UBE?AVC3DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@Get@4")
#pragma comment(linker, "/alternatename:?GetStrikeEventHelperName@CCombatActionBase@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetTotalTimeSeconds@CCombatActionBase@@UBEMXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetWeaponTrailUsedInStrikeAction@CCombatActionBase@@MBEPAVCTCWeaponTrail@@AAJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?Initialise@CCreatureAction_SummonerFlameSlice@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?InitialiseActionMovement@CCombatActionBase@@MAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsAbleToBeAttacked@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsActionReadyForInterruption@CCombatActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsActionReadyForInterruptionByMovement@CCombatActionBase@@UBE_NABVC3DVector@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsActionWithStrikeEventHelperName@CCombatActionBase@@MBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsAffectedByHaste@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsAffectedByHeroStats@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsAllowingAnimationMovementToMoveSpeakAndWaitCameras@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsAlwaysPhysicsPushableBySelfAvoidance@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsAlwaysUseAnimationMovement@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsBlockCounter@CCombatActionBase@@MBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsBlockable@CCombatActionBase@@MBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsClearingMovementVector@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsDecapitatingAttack@CCombatActionBase@@MBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsKnockdownStrike@CCombatActionBase@@MBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsMeleeFlourish@CCombatActionBase@@MBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsMovementUsingPhysics@CCombatActionBase@@MBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsOverrideableByActionOfSamePriority@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsPartOfComboChain@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsPhysicsPushableByHero@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsPlayHitResponse@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsPlayingAnimation@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsPreventingLookTurning@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsPreventingNormalMovement@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsPreventingQuickAccessItemUsage@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsQueuable@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsStrikeAction@CCombatActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsStrikeEvent@CCombatActionBase@@UBE_NJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsStrikeEventActive@CCombatActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsStrikeEventFinishedBeingActive@CCombatActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsToAlignWithGroundNormal@CCombatActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsToCauseRecoil@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsToEvadeAllHits@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsToFaceTarget@CCombatActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsToFaceTargetAtStart@CCreatureAction_SummonerFlameSlice@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsToHaveEmptyHands@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsToHitProneThings@CCombatActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsToPerformActionOnStrike@CCombatActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsToReplaceItemIfRemoved@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsToUseRotationInAnimation@CCombatActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsUsingAnimationMovement@CCombatActionBase@@MBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsUsingForcedMovement@CCreatureActionBase@@MBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsVitalStrike@CCombatActionBase@@MBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnAnimationLoaded@CCombatActionBase@@MAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnBlowBlocked@CCombatActionBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnFollowUpActionFailedToAdd@CCreatureActionBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnFrameUpdate@CCreatureActionBase@@UAEXM@Z=_Unused")
#pragma comment(linker, "/alternatename:?OverrideFaceWithDefault@CCreatureActionBase@@MBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?PerformAction@CCreatureAction_SummonerFlameSlice@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?PreventSneaking@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?SetHitDirection@CCreatureActionBase@@UAEXVC3DVector@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetHitPosition@CCreatureActionBase@@UAEXVC3DVector@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetHitter@CCreatureActionBase@@UAEXABVCThing@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@Set@12")
#pragma comment(linker, "/alternatename:?UpdateActionMoveToPos@CCombatActionBase@@MAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdateActionRunningTime@CCombatActionBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Validate@CBaseObject@@UBEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?WaitForMeshToLoad@CCreatureActionBase@@MBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:@Function@12=??0CCreatureAction_SummonerFlameSlice@@QAE@ABV0@@Z")
extern "C" const unsigned int ActionTable[], PointerTable[];
#pragma comment(linker, "/alternatename:_ActionTable=??_7CCreatureAction_SummonerFlameSlice@@6B@")
#pragma comment(linker, "/alternatename:_PointerTable=??_7?$CIntelligentPointer@VCThing@@@@6B@")
int main()
{
    static int thing; unsigned int before[0x120 / 4];
    for (int n = 0; n < 2; ++n)
    {
        for (int i = 0; i < 0x120 / 4; ++i) { g_to[i] = 0xA0000000 + i; g_from[i] = before[i] = 0xB0000000 + i; }
        g_step = 0; g_thing = n ? &thing : 0;
        CHECK(Function(g_to, 0, g_from) == g_to && g_step == 4);
        CHECK(!memcmp(g_from, before, sizeof before));
        CHECK(g_to[0] == (unsigned int)ActionTable && g_to[0x114 / 4] == (unsigned int)PointerTable && g_to[0x118 / 4] == (unsigned int)g_thing);
        for (int i = 1; i < 0x120 / 4; ++i) if (i != 0x114 / 4 && i != 0x118 / 4) CHECK(g_to[i] == 0xA0000000 + i);
    }
    printf(g_fails ? "006f89f0_TEST FAIL\n" : "006f89f0_TEST PASS\n");
    return g_fails ? 1 : 0;
}

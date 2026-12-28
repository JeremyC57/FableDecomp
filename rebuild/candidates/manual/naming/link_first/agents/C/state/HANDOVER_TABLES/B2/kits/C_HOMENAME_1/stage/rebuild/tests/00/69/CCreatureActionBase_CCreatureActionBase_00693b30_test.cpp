// Behaviour test for 0x00693B30: CCreatureActionBase::CCreatureActionBase(creature, duration, action fraction, animation, sounds, group, priority) -- an action with an animation
// Every field, the bytes that stay unset, the calls in their order, the empty map with its header node, and the action number, which is taken after the animation is set.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??1?$_Rb_tree@JU?$pair@$$CBJVCCharString@@@std@@U?$_Select1st@U?$pair@$$CBJVCCharString@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCCharString@@@std@@@2@@std@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CCreatureActionBase@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThing@@@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThingCreatureBase@@@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_GCCreatureActionBase@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?AllowsCombinationAnims@CCreatureActionBase@@MBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?CanAnimationTransitionOut@CCreatureActionBase@@MBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?EditUpdate@CCreatureActionBase@@UAEXM@Z=_Unused")
#pragma comment(linker, "/alternatename:?FinishAction@CCreatureActionBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?FrameUpdate@CCreatureActionBase@@MAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetActionSpeedParameter@CCreatureActionBase@@MBEMXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetActionStartRunningTimeSeconds@CCreatureActionBase@@MBEMXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetAnimDelayTime@CCreatureActionBase@@UBEJXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetAnimExtraFlags@CCreatureActionBase@@UBEKXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetAnimationIndex@CCreatureActionBase@@UBEJXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetAnimationTransitionInTime@CCreatureActionBase@@UBEJXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetAnimationTransitionOutTime@CCreatureActionBase@@UBEJXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetFrameUpdateTime@CCreatureActionBase@@MBEMXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetStrikeEventHelperName@CCreatureActionBase@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetTotalTimeSeconds@CCreatureActionBase@@UBEMXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetWeaponTrailUsedInStrikeAction@CCreatureActionBase@@UBEPAVCTCWeaponTrail@@AAJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?Initialise@CCreatureActionBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?InitialiseActionMovement@CCreatureActionBase@@MAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsAbleToBeAttacked@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsActionReadyForInterruption@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsActionReadyForInterruptionByMovement@CCreatureActionBase@@UBE_NABVC3DVector@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsActionWithStrikeEventHelperName@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsAffectedByHaste@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsAffectedByHeroStats@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsAllowingAnimationMovementToMoveSpeakAndWaitCameras@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsAlwaysPhysicsPushableBySelfAvoidance@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsAlwaysUseAnimationMovement@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsBlockCounter@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsBlockable@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsClearingMovementVector@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsDecapitatingAttack@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsKnockdownStrike@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsMeleeFlourish@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsMovementUsingPhysics@CCreatureActionBase@@MBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsOverrideableByActionOfSamePriority@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsPartOfComboChain@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsPhysicsPushableByHero@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsPlayHitResponse@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsPlayingAnimation@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsPreventingLookTurning@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsPreventingNormalMovement@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsPreventingQuickAccessItemUsage@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsQueuable@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsStrikeAction@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsStrikeEvent@CCreatureActionBase@@UBE_NJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsStrikeEventActive@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsStrikeEventFinishedBeingActive@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsToCauseRecoil@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsToEvadeAllHits@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsToHaveEmptyHands@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsToReplaceItemIfRemoved@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsUsingAnimationMovement@CCreatureActionBase@@MBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsUsingForcedMovement@CCreatureActionBase@@MBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsVitalStrike@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnAnimationLoaded@CCreatureActionBase@@MAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnBlowBlocked@CCreatureActionBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnFollowUpActionFailedToAdd@CCreatureActionBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnFrameUpdate@CCreatureActionBase@@UAEXM@Z=_Unused")
#pragma comment(linker, "/alternatename:?OverrideFaceWithDefault@CCreatureActionBase@@MBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?PreventSneaking@CCreatureActionBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?SetHitDirection@CCreatureActionBase@@UAEXVC3DVector@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetHitPosition@CCreatureActionBase@@UAEXVC3DVector@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetHitter@CCreatureActionBase@@UAEXABVCThing@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?UpdateActionMoveToPos@CCreatureActionBase@@MAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdateActionRunningTime@CCreatureActionBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Validate@CBaseObject@@UBEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?WaitForMeshToLoad@CCreatureActionBase@@MBE_NXZ=_Unused")
extern "C" void* __fastcall Function(void* object, void* edx, void* creature, float duration, float fraction, const void* animation, const long* sounds, long group, long priority);
#pragma comment(linker, "/alternatename:@Function@36=??0CCreatureActionBase@@QAE@AAVCThingCreatureBase@@MMABVCAnimationEntry@@ABVCSoundPair@@JJ@Z")

extern "C" void* TableAction[]; extern "C" void* TableCreature[]; extern "C" void* TableThing[];
#pragma comment(linker, "/alternatename:_TableAction=??_7CCreatureActionBase@@6B@")
#pragma comment(linker, "/alternatename:_TableCreature=??_7?$CIntelligentPointer@VCThingCreatureBase@@@@6B@")
#pragma comment(linker, "/alternatename:_TableThing=??_7?$CIntelligentPointer@VCThing@@@@6B@")
static char g_object[0x300], g_want[sizeof g_object]; extern "C" { long g_nextID; }
static void Log(const char* what, const void* where) { sprintf(g_log + strlen(g_log), "%s+%x ", what, (unsigned)((const char*)where - g_object)); }      // with the offset in the object
template<class T> static void Want(int offset, T value) { memcpy(g_want + offset, &value, sizeof value); }
static void Zero(int offset, int size) { memset(g_want + offset, 0, size); }
extern "C" void* __fastcall Base(void* object) { Log("base", object); At<void*>(object, 4) = 0; return object; }
extern "C" void* __fastcall Pointer(void* pointer) { Log("pointer", pointer); At<void*>(pointer, 4) = 0; return pointer; }
#pragma comment(linker, "/alternatename:??0CBaseObject@@IAE@XZ=@Base@4")
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@Pointer@4")
#pragma comment(linker, "/alternatename:?StaticCurrentActionID@CCreatureActionBase@@0JA=_g_nextID")
static void Fields(long group, long priority, long id)                                       // what both constructors set; the two vectors at +54 and +68 stay unset
{
    Want(0, (void*)TableAction); Zero(4, 4); Want(8, (void*)TableCreature); Zero(0xC, 4); Want(0x10, 1L); Want(0x14, 1L); Zero(0x18, 8); Want(0x20, group); Want(0x24, priority); Want(0x28, id); Want(0x2C, (void*)TableThing);
    Zero(0x30, 28); Want(0x4C, -1L); Want(0x50, -1L); Zero(0x60, 8); Zero(0x74, 28);
    long* node = At<long*>(g_object, 0x90); Want(0x90, (void*)node); Zero(0x94, 4); Zero(0x9C, 12); CHECK((node[0] & 255) == 0 && node[1] == 0 && node[2] == (long)node && node[3] == (long)node);          // the empty map and its header node
}
static void Compare()
{
    for (int i = 0; i < (int)sizeof g_object; ++i) if (g_object[i] != g_want[i] && (i < 0x98 || i > 0x9B)) { ++g_fails; printf("offset %x is %02x, expected %02x\n", i, (unsigned char)g_object[i], (unsigned char)g_want[i]); }   // +98: the map's empty comparison object
}

static char g_creature[16], g_animation[16];
extern "C" void __fastcall SetPItem(void* pointer, void*, void* item) { Log("item", pointer); CHECK(item == g_creature); At<void*>(pointer, 4) = item; }
extern "C" void __fastcall SetAnimation(void* object, void*, const void* animation, float duration, float fraction)
{
    Log("animation", object); CHECK(animation == g_animation && duration == 2.5f && fraction == 0.25f && At<long>(object, 0x28) == 0 && At<long>(object, 0x10) == 1 && At<long>(object, 0xA4) == 0); g_nextID += 10; At<long>(object, 0x10) = 75;
}
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetPItem@12")
#pragma comment(linker, "/alternatename:?SetAnimation@CCreatureActionBase@@IAEXABVCAnimationEntry@@MM@Z=@SetAnimation@20")
int main()
{
    static const long sounds[2] = { 0x1234, 0x5678 };
    for (long id = 41; id < 44; ++id) {
        memset(g_object, 0xAB, sizeof g_object); memset(g_want, 0xAB, sizeof g_want); g_nextID = id;
        void* dirty = malloc(24); memset(dirty, 0xCD, 24); free(dirty);            // the header node must not be right by chance
        CHECK(Function(g_object, 0, g_creature, 2.5f, 0.25f, g_animation, sounds, 0x61 + id, 0x71 - id) == g_object); EXPECT("base+0 pointer+8 item+8 pointer+2c animation+0 "); CHECK(g_nextID == id + 11);
        Fields(0x61 + id, 0x71 - id, id + 10); Want(0xC, (void*)g_creature); Want(0x10, 75L); Want(0x34, sounds[0]); Want(0x38, sounds[1]); Compare();
    }
    printf(g_fails ? "00693b30_TEST FAIL\n" : "00693b30_TEST PASS\n");
    return g_fails ? 1 : 0;
}

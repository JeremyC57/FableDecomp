// Behaviour test for 0x00D408B0 NScript::CQ_GuildTrainingScript::CSpeedFriend::Main(): links the row's object. Its callees are defined here and write a log:
//   P SetPredicate (the predicate holds a counted copy of Me), F NewScriptFrame, t / T IsActiveThreadTerminating false / true, C resource constructed, V IsValid, R Release,
//   s / S StartScriptingEntity(Me, resource, 4) false / true, H SetIsPushableByHero(copy of Me, false), D resource destroyed.
// Main runs once for every place where the thread can end; the counted copies are released again each time.
#include <stdio.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??0CBaseObject@@IAE@XZ=@BaseObjectCtor@4")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@BaseClassDtor@4")
#pragma comment(linker, "/alternatename:??1CBaseObject@@MAE@XZ=@BaseObjectDtor@4")
#pragma comment(linker, "/alternatename:??RCIsThingConscious@NScript@@UBE_NXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:??_GCBaseClass@@UAEPAXI@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:??_GCIsThingConscious@NScript@@UAEPAXI@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:??_GCScriptGameResourceObjectBase@@UAEPAXI@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:??_GCScriptThing@@UAEPAXI@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?AskHeroQuestion@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDABVCCharString@@22_N3@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?ClearAllActions@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?ClearAllActionsIncludingLoopingAnimations@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?ClearCommands@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?Clone@CIsThingConscious@NScript@@UBEPAVCPredicateBase@2@XZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?Converse@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@PBD@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?DecrementScriptCounter@CScriptThing@@UAEXXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?DropGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?FireProjectileWeaponAtTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?FollowPreCalculatedRoute@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@W4EScriptEntityMoveType@@_N2@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?FollowThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@M_N@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?GetActivationTriggerStatus@CScriptThing@@UBE_NXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?GetAngleXY@CScriptThing@@UBEMXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?GetCurrentMapName@CScriptThing@@UBE?AVCCharString@@XZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?GetCurrentScriptPriority@CScriptThing@@UBE?AW4EScriptAIPriority@@XZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?GetCurrentStateGroupType@CScriptThing@@UBE?AW4EAIStateGroupType@@XZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?GetDataString@CScriptThing@@UBE?AVCCharString@@XZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?GetDefName@CScriptThing@@UBE?AVCCharString@@XZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?GetFocalPos@CScriptThing@@UBE?AVC3DVector@@XZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?GetHomeMapName@CScriptThing@@UBE?AVCCharString@@XZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?GetHomePos@CScriptThing@@UBE?AVC3DVector@@XZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?GetName@CScriptThing@@UBEABVCCharString@@XZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?GetPThing@CScriptThing@@UBEPAVCThing@@XZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?GetPThingUniqueID@CScriptThing@@UBE_KXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?GetPos@CScriptThing@@UBEABVC3DVector@@XZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?GetScriptCounter@CScriptThing@@UAEJXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?GetScriptThing@CScriptGameResourceObjectScriptedThingBase@@UBE?AVCScriptThing@@XZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?IncrementScriptCounter@CScriptThing@@UAEXXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ=@IsTerminating@4")
#pragma comment(linker, "/alternatename:?IsAlive@CScriptThing@@UBE_NXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?IsAwareOfHero@CScriptThing@@UBE_NXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?IsBeingCarriedBy@CScriptThing@@UBE_NABVCCharString@@@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?IsDead@CScriptThing@@UBE_NXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?IsEqualTo@CScriptThing@@MBE_NABV1@@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?IsFollowActionRunning@CScriptGameResourceObjectScriptedThingBase@@UBE_NABVCScriptThing@@@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?IsFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?IsNull@CScriptThing@@UBE_NXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?IsOpenDoor@CScriptThing@@UBE_NXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?IsPerformingScriptTask@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?IsSneaking@CScriptThing@@UBE_NXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?IsSummonedCreature@CScriptThing@@UBE_NXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?IsUnconscious@CScriptThing@@UBE_NXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?IsUsable@CScriptThing@@UBE_NXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?IsValid@CScriptGameResourceObjectScriptedThingBase@@QBE_NXZ=@IsValid@4")
#pragma comment(linker, "/alternatename:?MoveToAndPickUpGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXAAVCScriptThing@@W4EScriptEntityMoveType@@_N@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MoveToPosition@CScriptGameResourceObjectScriptedThingBase@@UAEXABVC3DVector@@MW4EScriptEntityMoveType@@_N2@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MoveToThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@MW4EScriptEntityMoveType@@_N222@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgAttackedWithBareHandsWithoutHittingAnything@CScriptThing@@UBE_NXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgAttackedWithMeleeWeaponWithoutHittingAnything@CScriptThing@@UBE_NXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgExpressionPerformedTo@CScriptThing@@UBE_NAAVCCharString@@@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgGetThingsKilled@CScriptThing@@UBE_NAAV?$vector@KV?$allocator@K@std@@@std@@@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithBareHands@CScriptThing@@UBE_NXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithMeleeWeapon@CScriptThing@@UBE_NXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithRangedWeapon@CScriptThing@@UBE_NXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithBareHands@CScriptThing@@UBE_NXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithMeleeWeapon@CScriptThing@@UBE_NXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithRangedWeapon@CScriptThing@@UBE_NXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgHowLongWasExpressionPerformed@CScriptThing@@UBEJXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgIsHitBy@CScriptThing@@UBE_NABVCCharString@@@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyNonAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnySpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgIsHitBySpecialAbilityFrom@CScriptThing@@UBE_NW4EHeroAbility@@ABVCCharString@@@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithDecapitate@CScriptThing@@UBE_NABVCCharString@@@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithFlourish@CScriptThing@@UBE_NABVCCharString@@@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithProjectileWeapon@CScriptThing@@UBE_NABVCCharString@@AAM@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithWeapon@CScriptThing@@UBE_NABVCCharString@@0@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgIsKicked@CScriptThing@@UBE_NXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgIsKilledBy@CScriptThing@@UBE_NABVCCharString@@@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgIsKnockedOutBy@CScriptThing@@UBE_NABVCCharString@@@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgIsPresentedWithItem@CScriptThing@@UBE_NAAVCCharString@@@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgIsTalkedToBy@CScriptThing@@UBE_NABVCCharString@@@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgIsTriggeredBy@CScriptThing@@UBE_NABVCCharString@@@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgIsUsedBy@CScriptThing@@UBE_NABVCCharString@@@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgOnCutSceneAnimEvent@CScriptThing@@UBE_NAAVCCharString@@@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgOnMoralityChanged@CScriptThing@@UBE_NAAJ@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgOpenedChest@CScriptThing@@UBE_NXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyNonAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgPerformedAnySpecialAbility@CScriptThing@@UBE_NXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgPerformedFlourish@CScriptThing@@UBE_NXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgPerformedSpecialAbility@CScriptThing@@UBE_NW4EHeroAbility@@@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgPerformedSuccessfulFlourish@CScriptThing@@UBE_NXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgReceivedInventoryItem@CScriptThing@@UBE_NXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgReceivedMoney@CScriptThing@@UBE_NAAJ@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgTalkedToAnyone@CScriptThing@@UBE_NXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgWhoExpressedToMe@CScriptThing@@UBE?AV1@XZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgWhoHitMe@CScriptThing@@UBE?AV1@XZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgWhoKilledMe@CScriptThing@@UBE?AV1@XZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgWhoKnockedMeOut@CScriptThing@@UBE?AV1@XZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?MsgWhoTalkedToMe@CScriptThing@@UBE?AV1@XZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?PerformExpression@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@ABVCCharString@@@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?PlayAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@_N111111@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?PlayCombatAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@_N11111@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?PlayLoopingAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@J_N111111@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?Release@CScriptGameResourceObjectScriptedThingBase@@QAEXXZ=@Release@4")
#pragma comment(linker, "/alternatename:?SetActivationTriggerStatus@CScriptThing@@UAEX_N@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?SetAsUsable@CScriptThing@@UAEX_N@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?SetDataString@CScriptThing@@UAEXABVCCharString@@@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?SetFriendsWithEverythingFlag@CScriptThing@@UAEX_N@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?SetPredicate@CEntityScriptBase@@QAEXABVCPredicateBase@NScript@@@Z=@SetPredicate@12")
#pragma comment(linker, "/alternatename:?SetToKillOnLevelUnload@CScriptThing@@UAEX_N@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@KW4ETextGroupSelectionMethod@@_N22@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDW4ETextGroupSelectionMethod@@_N33@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?StopFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?SummonerLightningOrbAttackTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?UnsheatheWeapons@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?UpdateThingAttachment@CScriptThing@@UAEXXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?Validate@CBaseObject@@UBEXXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?Validate@CScriptGameResourceObjectScriptedThingBase@@MBEXXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?Wait@CScriptGameResourceObjectScriptedThingBase@@UAEXM@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?WaitForEntityToFinishPerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?WaitWhilePerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=@NotCalled@4")
struct Block { long refs; void (__fastcall* destroy)(void*); void* object; };
struct Thing { void* vft; void* imp; Block* info; };
struct Game { void** vft; };
struct Script { void* vft; Game* game; Thing me; };
extern "C" void __fastcall MainRow(Script* self);
#pragma comment(linker, "/alternatename:@MainRow@4=?Main@CSpeedFriend@CQ_GuildTrainingScript@NScript@@EAEXXZ")

static char g_log[256]; static int g_n, g_bad, g_asks, g_endAt, g_tries, g_startAt; static bool g_valid;
static Script g_script; static Block g_block; static void* g_thingTable; static void* g_resource;
static void Note(char c) { if (g_n < 255) { g_log[g_n++] = c; g_log[g_n] = 0; } }
#define WANT(x) do { if (!(x)) { ++g_bad; printf("line %d: %s\n", __LINE__, #x); } } while (0)
static bool IsCopy(const Thing& t, long refs) { return t.vft != g_script.me.vft && t.imp == g_script.me.imp && t.info == &g_block && g_block.refs == refs; }
extern "C" {
void __fastcall SetPredicate(Script* self, int, void** predicate)
{ Note('P'); WANT(self == &g_script); const Thing& t = *(Thing*)(predicate + 1); WANT(predicate[0] != 0 && predicate[0] != t.vft); WANT(IsCopy(t, 2)); g_thingTable = t.vft; }
bool __fastcall IsTerminating(Script* self) { WANT(self == &g_script); bool end = ++g_asks >= g_endAt; Note(end ? 'T' : 't'); return end; }
void __fastcall BaseObjectCtor(void* self) { Note('C'); g_resource = self; memset((char*)self + 4, 0xCC, 12); }
void __fastcall BaseObjectDtor(void* self) { Note('D'); WANT(self == g_resource); }
void __fastcall BaseClassDtor(void*) { }
bool __fastcall IsValid(void** self) { Note('V'); WANT(self == g_resource && self[2] == 0 && self[3] == 0); return g_valid; }
void __fastcall Release(void* self) { Note('R'); WANT(self == g_resource); }
void __fastcall NotCalled(void*) { Note('?'); ++g_bad; }
}
static void __fastcall NewFrame(Game* g) { Note('F'); WANT(g == g_script.game); }
static bool __fastcall Start(Game* g, int, Thing* me, void* resource, int priority)
{ bool ok = ++g_tries >= g_startAt; Note(ok ? 'S' : 's'); WANT(g == g_script.game && me == &g_script.me && resource == g_resource && priority == 4); return ok; }
static void __fastcall SetPushable(Game* g, int, Thing copy, int on)
{ Note('H'); WANT(g == g_script.game && (on & 0xff) == 0); WANT(IsCopy(copy, 2) && copy.vft == g_thingTable); --copy.info->refs; }
static void __fastcall NotASlot(void*) { Note('?'); ++g_bad; }
static void __fastcall Never(void*) { Note('!'); ++g_bad; }

static bool Run(bool valid, int startAt, int endAt, const char* want)
{
    static void* table[0xd40 / 4]; for (int i = 0; i < 0xd40 / 4; ++i) table[i] = (void*)NotASlot;
    table[0x1c / 4] = (void*)NewFrame; table[0x20 / 4] = (void*)Start; table[0xd30 / 4] = (void*)SetPushable;
    static Game game; game.vft = table; static int imp;
    g_script.vft = 0; g_script.game = &game; g_script.me.vft = &imp; g_script.me.imp = &imp; g_script.me.info = &g_block;
    g_block.refs = 1; g_block.destroy = Never; g_block.object = &imp;
    g_n = g_asks = g_tries = 0; g_log[0] = 0; g_bad = 0; g_valid = valid; g_startAt = startAt; g_endAt = endAt; g_resource = 0;
    MainRow(&g_script);
    WANT(g_block.refs == 1);
    if (strcmp(g_log, want) == 0 && !g_bad) return true;
    printf("FAIL valid %d start %d end %d: %s, wanted %s\n", valid, startAt, endAt, g_log, want); return false;
}

int main()
{
    bool ok = Run(false, 1, 1, "PFT");
    ok &= Run(false, 1, 2, "PFtCVSTD");
    ok &= Run(true, 1, 2, "PFtCVRSTD");
    ok &= Run(false, 1, 3, "PFtCVStHFTD");
    ok &= Run(false, 1, 5, "PFtCVStHFtFtFTD");
    ok &= Run(false, 2, 2, "PFtCVsFTD");
    ok &= Run(false, 2, 3, "PFtCVsFtSTD");
    ok &= Run(true, 3, 6, "PFtCVRsFtsFtStHFtFTD");
    if (ok) printf("00d408b0_TEST PASS\n");
    return ok ? 0 : 1;
}

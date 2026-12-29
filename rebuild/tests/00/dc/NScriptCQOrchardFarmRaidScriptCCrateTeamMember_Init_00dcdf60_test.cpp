// Behaviour test for 0x00DCDF60 CCrateTeamMember::Init, linked with the row's own object: the team by the thing's name, the orders to the game for each of the four cases
// (bandit or guard, the hero's side or not), the data string, the team's two counters, the states, and the release of the thing to patrol to.
#pragma comment(linker, "/alternatename:@Row@8=?Init@CCrateTeamMember@CQ_OrchardFarmRaidScript@NScript@@EAEXXZ")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringText@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringEnd@8")
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=@BaseNew@8")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@BaseEnd@8")
// Never called here: the rest of what the object names.
#pragma comment(linker, "/alternatename:?IsEqualTo@CScriptThing@@MBE_NABV1@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsNull@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsDead@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsAlive@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetScriptCounter@CScriptThing@@UAEJXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?DecrementScriptCounter@CScriptThing@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IncrementScriptCounter@CScriptThing@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?UpdateThingAttachment@CScriptThing@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SetToKillOnLevelUnload@CScriptThing@@UAEX_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetActivationTriggerStatus@CScriptThing@@UAEX_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetActivationTriggerStatus@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SetFriendsWithEverythingFlag@CScriptThing@@UAEX_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetAsUsable@CScriptThing@@UAEX_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsSummonedCreature@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsOpenDoor@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsBeingCarriedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsUsable@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsUnconscious@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsKicked@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgOnCutSceneAnimEvent@CScriptThing@@UBE_NAAVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgOnMoralityChanged@CScriptThing@@UBE_NAAJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgPerformedSuccessfulFlourish@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgPerformedFlourish@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgGetThingsKilled@CScriptThing@@UBE_NAAV?$vector@KV?$allocator@K@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgTalkedToAnyone@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgAttackedWithBareHandsWithoutHittingAnything@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgAttackedWithMeleeWeaponWithoutHittingAnything@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithBareHands@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithBareHands@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithRangedWeapon@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithRangedWeapon@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithMeleeWeapon@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithMeleeWeapon@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgOpenedChest@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyNonAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnySpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitBySpecialAbilityFrom@CScriptThing@@UBE_NW4EHeroAbility@@ABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyNonAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgPerformedAnySpecialAbility@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgPerformedSpecialAbility@CScriptThing@@UBE_NW4EHeroAbility@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgReceivedInventoryItem@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsPresentedWithItem@CScriptThing@@UBE_NAAVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgReceivedMoney@CScriptThing@@UBE_NAAJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgWhoKnockedMeOut@CScriptThing@@UBE?AV1@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsKnockedOutBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgHowLongWasExpressionPerformed@CScriptThing@@UBEJXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgWhoExpressedToMe@CScriptThing@@UBE?AV1@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgExpressionPerformedTo@CScriptThing@@UBE_NAAVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgWhoTalkedToMe@CScriptThing@@UBE?AV1@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsTalkedToBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgWhoHitMe@CScriptThing@@UBE?AV1@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithProjectileWeapon@CScriptThing@@UBE_NABVCCharString@@AAM@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithWeapon@CScriptThing@@UBE_NABVCCharString@@0@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithDecapitate@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithFlourish@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsUsedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgWhoKilledMe@CScriptThing@@UBE?AV1@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsKilledBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsTriggeredBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsAwareOfHero@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsSneaking@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetCurrentScriptPriority@CScriptThing@@UBE?AW4EScriptAIPriority@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetCurrentStateGroupType@CScriptThing@@UBE?AW4EAIStateGroupType@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetPThingUniqueID@CScriptThing@@UBE_KXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetPThing@CScriptThing@@UBEPAVCThing@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetAngleXY@CScriptThing@@UBEMXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetHomeMapName@CScriptThing@@UBE?AVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetCurrentMapName@CScriptThing@@UBE?AVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetHomePos@CScriptThing@@UBE?AVC3DVector@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetPos@CScriptThing@@UBEABVC3DVector@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetFocalPos@CScriptThing@@UBE?AVC3DVector@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SetDataString@CScriptThing@@UAEXABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetDataString@CScriptThing@@UBE?AVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetDefName@CScriptThing@@UBE?AVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetName@CScriptThing@@UBEABVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCScriptThing@@UAEPAXI@Z=_Unexpected")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct SNode; 
#pragma pack(push, 1)
struct SText { const char* Chars; unsigned long Length; unsigned long Room; unsigned char Fast; long Refs; };   // CCharStringData, 17 bytes
#pragma pack(pop)
struct SPair { SText* Key; long Value; };                                   // pair<const CCharString, long>
struct SNode { bool Black; SNode* Parent; SNode* Left; SNode* Right; SPair Item; };   // colour +0, parent +4, left +8, right +0x0c, value +0x10
struct STree { SNode* Header; unsigned long Count; long Less; };
static int g_line = 0;
#define NEED(x) if (!(x)) { if (!g_line) g_line = __LINE__; }
extern "C" void __cdecl Unexpected() { printf("FAIL a call that is not expected\n"); exit(1); }
static void Text(SText& t, const char* chars) { t.Chars = chars; t.Length = (unsigned long)strlen(chars); t.Refs = 1; }
static void Put(SNode& n, bool black, SNode* parent, SNode* left, SNode* right) { n.Black = black; n.Parent = parent; n.Left = left; n.Right = right; }
static int Done(const char* pass) { if (g_line) { printf("FAIL line %d\n", g_line); return 1; } printf("%s\n", pass); return 0; }
static char g_log[4000]; static int g_live = 0;                             // the order of the calls, and the strings that are alive
static void Log(const char* what) { if (strlen(g_log) + strlen(what) < sizeof(g_log) - 2) strcat(g_log, what); }
static SText g_pool[400]; static int g_used = 0;
static SText* Make(const char* chars) { SText* t = &g_pool[g_used < 399 ? g_used++ : 399]; Text(*t, chars); return t; }
extern "C" SText** __fastcall StringNew(SText** self, int) { ++g_live; *self = 0; return self; }                                  // 0x0099E4B0
extern "C" SText** __fastcall StringText(SText** self, int, const char* chars, long length) { NEED(length == -1); ++g_live; *self = Make(chars); return self; }   // 0x0099EBF0
extern "C" SText** __fastcall StringCopy(SText** self, int, SText* const* other) { ++g_live; *self = *other; return self; }       // 0x0099EC30
extern "C" SText** __fastcall StringAssign(SText** self, int, SText* const* other) { *self = *other; return self; }               // 0x0099EFB0
extern "C" void __fastcall StringEnd(SText** self, int) { --g_live; *self = 0; }                                                 // 0x0099EAE0
static const char* Chars(SText* t) { return t ? t->Chars : "(none)"; }
static void Expect(const char* log, int line) { if (strcmp(g_log, log) != 0 && !g_line) { printf("log %s\nnot %s\n", g_log, log); g_line = line; } if (g_live != 0 && !g_line) { printf("live %d\n", g_live); g_line = line; } g_log[0] = 0; g_live = 0; }
struct SInfo { unsigned long RefCount; void (__fastcall* DeleteFunc)(void*); void* Data; };                 // CCPPointerInfo
struct SThing { void** Slots; void* Data; SInfo* Info; };                                                   // CScriptThing, 12 bytes
struct SGame { void** Slots; };                                                                             // CGameScriptInterface
static void* g_gameSlots[918]; static void* g_thingSlots[79]; static SGame g_game = { g_gameSlots };
static void Slots() { int i; for (i = 0; i < 918; ++i) g_gameSlots[i] = (void*)Unexpected; for (i = 0; i < 79; ++i) g_thingSlots[i] = (void*)Unexpected; }
struct SManager { long StateCounter[6]; long MemberCount; long Rest[9]; };                                  // 0x40 bytes
struct SQuest { unsigned char Base[0x78]; long HeroTeam; unsigned char Pad[0x10]; SManager Teams[2]; };
struct SMember { void* Slots; SGame* Script; SThing Thing; SQuest* ParentClass; void* PMasterData; long CurrentAIState, PreviousAIState, TeamID, MemberState; SManager* MyTeam; SThing ThingToPatrolTo; };   // 0x3c bytes
static SMember g_member; static SQuest g_quest; static SThing g_hero; static SText* g_name; static int g_bases = 0;
extern "C" void* __fastcall BaseNew(void* self, int) { ++g_bases; return self; }
extern "C" void __fastcall BaseEnd(void* self, int) { --g_bases; }
static SText** __fastcall GetName(void* self, int) { NEED(self == &g_member.Thing); return &g_name; }
static void __fastcall SetDataString(void* self, int, SText* const* data) { NEED(self == &g_member.Thing); Log("data "); Log(Chars(*data)); }
static SThing* __fastcall GetHero(void* self, int) { NEED(self == &g_game); return &g_hero; }
static void __fastcall AddMarker(void* self, int, SThing* t, SText* const* name) { NEED(self == &g_game && t == &g_member.Thing); Log("mark "); Log(Chars(*name)); Log(";"); }
static void __fastcall SetIcon(void* self, int, SThing* t, bool on) { NEED(self == &g_game && t == &g_member.Thing && !on); Log("icon;"); }
static void __fastcall SetAlly(void* self, int, SThing* t, SThing* other) { NEED(self == &g_game && t == &g_member.Thing && other == &g_hero); Log("ally;"); }
static void __fastcall SetFaction(void* self, int, SThing* t, SText* const* name) { NEED(self == &g_game && t == &g_member.Thing); Log("in "); Log(Chars(*name)); Log(";"); }
static void __fastcall SetTurncoat(void* self, int, SThing* t, bool on) { NEED(self == &g_game && t == &g_member.Thing && !on); Log("turn;"); }
static int g_deletes = 0; static char g_patrol;
static void __fastcall Delete(void* data) { NEED(data == &g_patrol); ++g_deletes; }
extern "C" void __fastcall Row(SMember* self, int);
static void Try(const char* name, long heroTeam, long team, const char* log, unsigned long references, int line)
{
    memset(&g_quest, 0, sizeof(g_quest)); g_quest.HeroTeam = heroTeam; for (int i = 0; i < 2; ++i) { g_quest.Teams[i].MemberCount = 10 + i; g_quest.Teams[i].StateCounter[0] = 20 + i; }
    memset(&g_member, 0xff, sizeof(g_member)); g_member.Script = &g_game; g_member.Thing.Slots = g_thingSlots; g_member.ParentClass = &g_quest; g_name = name ? Make(name) : 0;
    SInfo* info = references ? (SInfo*)operator new(sizeof(SInfo)) : 0; g_deletes = 0; g_member.ThingToPatrolTo.Slots = g_thingSlots; g_member.ThingToPatrolTo.Data = info ? &g_patrol : 0; g_member.ThingToPatrolTo.Info = info;
    if (info) { info->RefCount = references; info->DeleteFunc = Delete; info->Data = &g_patrol; }
    Row(&g_member, 0); Expect(log, line);
    const SManager& mine = g_quest.Teams[team]; const SManager& other = g_quest.Teams[1 - team];
    bool good = g_member.TeamID == team && g_member.MyTeam == &mine && mine.MemberCount == 11 + team && mine.StateCounter[0] == 21 + team && other.MemberCount == 11 - team && other.StateCounter[0] == 21 - team;
    good = good && g_member.CurrentAIState == 2 && g_member.PreviousAIState == 2 && g_member.MemberState == 0 && g_bases == 0;
    good = good && g_member.ThingToPatrolTo.Data == 0 && g_member.ThingToPatrolTo.Info == 0 && g_member.ThingToPatrolTo.Slots == g_thingSlots && g_deletes == (references == 1);
    if (references > 1) { good = good && info->RefCount == references - 1; operator delete(info); }
    if (!good && !g_line) g_line = line;
}
int main()
{
    Slots(); g_thingSlots[1] = (void*)GetName; g_thingSlots[4] = (void*)SetDataString; g_gameSlots[70] = (void*)GetHero; g_gameSlots[350] = (void*)AddMarker;
    g_gameSlots[530] = (void*)SetIcon; g_gameSlots[599] = (void*)SetAlly; g_gameSlots[601] = (void*)SetFaction; g_gameSlots[744] = (void*)SetTurncoat;
    Try("BanditTeamMember", 1, 1, "in FACTION_BANDITS_FRIENDLY;ally;data BANDIT", 0, __LINE__);
    Try("BanditTeamMember", 0, 1, "in FACTION_BANDITS;mark HUD_ORB_RED_SMALL;turn;icon;data BANDIT", 1, __LINE__);
    Try("GuardTeamMember", 0, 0, "in FACTION_VILLAGERS;ally;data GUARD", 3, __LINE__);
    Try("GuardTeamMember", 1, 0, "in FACTION_GUARDS_ENEMY;mark HUD_ORB_RED_SMALL;icon;data GUARD", 2, __LINE__);
    Try("BanditTeamMembe", 1, 0, "in FACTION_GUARDS_ENEMY;mark HUD_ORB_RED_SMALL;icon;data GUARD", 1, __LINE__);
    Try(0, 0, 0, "in FACTION_VILLAGERS;ally;data GUARD", 0, __LINE__);      // a thing without a name is no bandit
    return Done("00dcdf60_TEST PASS");
}

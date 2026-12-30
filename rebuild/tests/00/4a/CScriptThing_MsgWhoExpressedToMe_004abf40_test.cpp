// Behaviour test for 0x004ABF40 CScriptThing::MsgWhoExpressedToMe, linked with the row's object: a script thing that stands for a thing passes the question on (slot +0x78);
// an empty one gives a copy of itself back and counts it.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static char g_words[2048];                                              // what the function did, in its order
static void Word(const char* s) { if (strlen(g_words) + strlen(s) < 2040) strcat(g_words, s); }
static void Number(long n) { char b[16]; sprintf(b, "%ld", n); Word(b); }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (%s)\n", __LINE__, #c, g_words); return 1; } } while (0)
template <class T> static void Put(void* object, int at, T value) { memcpy((char*)object + at, &value, sizeof value); }
template <class T> static T At(const void* object, int at, T*) { T value; memcpy(&value, (const char*)object + at, sizeof value); return value; }
#define AT(type, object, at) At((object), (at), (type*)0)
extern "C" void UnusedSlot() { printf("FAIL: a slot was called that the function does not use\n"); exit(3); }   // the other entries of the class tables
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsEqualTo@CScriptThing@@MBE_NABV1@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsNull@CScriptThing@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsDead@CScriptThing@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsAlive@CScriptThing@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetScriptCounter@CScriptThing@@UAEJXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?DecrementScriptCounter@CScriptThing@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IncrementScriptCounter@CScriptThing@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?UpdateThingAttachment@CScriptThing@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?SetToKillOnLevelUnload@CScriptThing@@UAEX_N@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?SetActivationTriggerStatus@CScriptThing@@UAEX_N@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetActivationTriggerStatus@CScriptThing@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?SetFriendsWithEverythingFlag@CScriptThing@@UAEX_N@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?SetAsUsable@CScriptThing@@UAEX_N@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsSummonedCreature@CScriptThing@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsOpenDoor@CScriptThing@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsBeingCarriedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsUsable@CScriptThing@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsUnconscious@CScriptThing@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgIsKicked@CScriptThing@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgOnCutSceneAnimEvent@CScriptThing@@UBE_NAAVCCharString@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgOnMoralityChanged@CScriptThing@@UBE_NAAJ@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgPerformedSuccessfulFlourish@CScriptThing@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgPerformedFlourish@CScriptThing@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgGetThingsKilled@CScriptThing@@UBE_NAAV?$vector@KV?$allocator@K@std@@@std@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgTalkedToAnyone@CScriptThing@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgAttackedWithBareHandsWithoutHittingAnything@CScriptThing@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgAttackedWithMeleeWeaponWithoutHittingAnything@CScriptThing@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithBareHands@CScriptThing@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithBareHands@CScriptThing@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithRangedWeapon@CScriptThing@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithRangedWeapon@CScriptThing@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithMeleeWeapon@CScriptThing@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithMeleeWeapon@CScriptThing@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgOpenedChest@CScriptThing@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyNonAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnySpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgIsHitBySpecialAbilityFrom@CScriptThing@@UBE_NW4EHeroAbility@@ABVCCharString@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyNonAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgPerformedAnySpecialAbility@CScriptThing@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgPerformedSpecialAbility@CScriptThing@@UBE_NW4EHeroAbility@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgReceivedInventoryItem@CScriptThing@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgIsPresentedWithItem@CScriptThing@@UBE_NAAVCCharString@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgReceivedMoney@CScriptThing@@UBE_NAAJ@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgWhoKnockedMeOut@CScriptThing@@UBE?AV1@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgIsKnockedOutBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgHowLongWasExpressionPerformed@CScriptThing@@UBEJXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgExpressionPerformedTo@CScriptThing@@UBE_NAAVCCharString@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgWhoTalkedToMe@CScriptThing@@UBE?AV1@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgIsTalkedToBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgWhoHitMe@CScriptThing@@UBE?AV1@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithProjectileWeapon@CScriptThing@@UBE_NABVCCharString@@AAM@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithWeapon@CScriptThing@@UBE_NABVCCharString@@0@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithDecapitate@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithFlourish@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgIsHitBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgIsUsedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgWhoKilledMe@CScriptThing@@UBE?AV1@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgIsKilledBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?MsgIsTriggeredBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsAwareOfHero@CScriptThing@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsSneaking@CScriptThing@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetCurrentScriptPriority@CScriptThing@@UBE?AW4EScriptAIPriority@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetCurrentStateGroupType@CScriptThing@@UBE?AW4EAIStateGroupType@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetPThingUniqueID@CScriptThing@@UBE_KXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetPThing@CScriptThing@@UBEPAVCThing@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetAngleXY@CScriptThing@@UBEMXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetHomeMapName@CScriptThing@@UBE?AVCCharString@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetCurrentMapName@CScriptThing@@UBE?AVCCharString@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetHomePos@CScriptThing@@UBE?AVC3DVector@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetPos@CScriptThing@@UBEABVC3DVector@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetFocalPos@CScriptThing@@UBE?AVC3DVector@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?SetDataString@CScriptThing@@UAEXABVCCharString@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetDataString@CScriptThing@@UBE?AVCCharString@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetDefName@CScriptThing@@UBE?AVCCharString@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetName@CScriptThing@@UBEABVCCharString@@XZ=_UnusedSlot")
static int g_sink = 0, g_turn = 0;
static void Dirty() { char room[6000]; memset(room, ++g_turn % 3 ? 0xa5 : 0x5a, sizeof room); g_sink += room[g_sink & 7]; }      // the stack below holds a pattern, another one each time, so that a missing start value is seen
static char g_thing[0x10], g_target[0x10], g_result[0x10]; static void* g_table[0x40];
static void* __fastcall Ask(void* target, int, void* result) { Word(target == g_target && result == g_result ? "ask; " : "ask?; "); return result; }
extern "C" const void* g_class[];
#pragma comment(linker, "/alternatename:_g_class=??_7CScriptThing@@6B@")
extern "C" void* __fastcall Message(const void* thing, int, void* result);
#pragma comment(linker, "/alternatename:@Message@12=?MsgWhoExpressedToMe@CScriptThing@@UBE?AV1@XZ")

int main()
{
    for (int i = 0; i < 0x40; ++i) g_table[i] = (void*)UnusedSlot;
    g_table[0x78 / 4] = (void*)Ask; Put(g_target, 0, (void*)g_table); long count = 3;
    memset(g_thing, 0x5a, sizeof g_thing); Put(g_thing, 4, (void*)g_target); Put(g_thing, 8, &count); memset(g_result, 0x5a, sizeof g_result);
    Dirty(); CHECK(Message(g_thing, 0, g_result) == (void*)g_result && strcmp(g_words, "ask; ") == 0 && count == 3 && AT(long, g_result, 0) == 0x5a5a5a5a);
    g_words[0] = 0; Put(g_thing, 4, 0L); Dirty(); CHECK(Message(g_thing, 0, g_result) == (void*)g_result && !g_words[0] && count == 4);
    CHECK(AT(const void*, g_result, 0) == (const void*)g_class && AT(long, g_result, 4) == 0 && AT(long*, g_result, 8) == &count && AT(long, g_result, 12) == 0x5a5a5a5a);
    Put(g_thing, 8, 0L); memset(g_result, 0x5a, sizeof g_result); Dirty(); CHECK(Message(g_thing, 0, g_result) == (void*)g_result && count == 4 && AT(long, g_result, 4) == 0 && AT(long, g_result, 8) == 0);
    puts("004abf40_TEST PASS");
    return 0;
}

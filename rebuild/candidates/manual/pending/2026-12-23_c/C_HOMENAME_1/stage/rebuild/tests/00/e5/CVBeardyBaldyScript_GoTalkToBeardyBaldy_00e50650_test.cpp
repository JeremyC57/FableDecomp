// Behaviour test for 0x00E50650: CV_BeardyBaldyScript::GoTalkToBeardyBaldy() -- marks the bald man on the small map and takes the mark from the barber
// Both things found or not, alive or not, the thread ending at the first or the second question. Every call in its order; every string and every owner is given back, the last owner destroys the thing.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??_GCScriptThing@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?DecrementScriptCounter@CScriptThing@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetActivationTriggerStatus@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetAngleXY@CScriptThing@@UBEMXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetCurrentMapName@CScriptThing@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetCurrentScriptPriority@CScriptThing@@UBE?AW4EScriptAIPriority@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetCurrentStateGroupType@CScriptThing@@UBE?AW4EAIStateGroupType@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetDataString@CScriptThing@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetDefName@CScriptThing@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetFocalPos@CScriptThing@@UBE?AVC3DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetHomeMapName@CScriptThing@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetHomePos@CScriptThing@@UBE?AVC3DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetName@CScriptThing@@UBEABVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPThing@CScriptThing@@UBEPAVCThing@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPThingUniqueID@CScriptThing@@UBE_KXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPos@CScriptThing@@UBEABVC3DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetScriptCounter@CScriptThing@@UAEJXZ=_Unused")
#pragma comment(linker, "/alternatename:?IncrementScriptCounter@CScriptThing@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsAwareOfHero@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsBeingCarriedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsDead@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsEqualTo@CScriptThing@@MBE_NABV1@@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsNull@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsOpenDoor@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSneaking@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSummonedCreature@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsUnconscious@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsUsable@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgAttackedWithBareHandsWithoutHittingAnything@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgAttackedWithMeleeWeaponWithoutHittingAnything@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgExpressionPerformedTo@CScriptThing@@UBE_NAAVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgGetThingsKilled@CScriptThing@@UBE_NAAV?$vector@KV?$allocator@K@std@@@std@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithBareHands@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithMeleeWeapon@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithRangedWeapon@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithBareHands@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithMeleeWeapon@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithRangedWeapon@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgHowLongWasExpressionPerformed@CScriptThing@@UBEJXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyNonAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnySpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitBySpecialAbilityFrom@CScriptThing@@UBE_NW4EHeroAbility@@ABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithDecapitate@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithFlourish@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithProjectileWeapon@CScriptThing@@UBE_NABVCCharString@@AAM@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithWeapon@CScriptThing@@UBE_NABVCCharString@@0@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsKicked@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsKilledBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsKnockedOutBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsPresentedWithItem@CScriptThing@@UBE_NAAVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsTalkedToBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsTriggeredBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsUsedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgOnCutSceneAnimEvent@CScriptThing@@UBE_NAAVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgOnMoralityChanged@CScriptThing@@UBE_NAAJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgOpenedChest@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyNonAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgPerformedAnySpecialAbility@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgPerformedFlourish@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgPerformedSpecialAbility@CScriptThing@@UBE_NW4EHeroAbility@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgPerformedSuccessfulFlourish@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgReceivedInventoryItem@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgReceivedMoney@CScriptThing@@UBE_NAAJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgTalkedToAnyone@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgWhoExpressedToMe@CScriptThing@@UBE?AV1@XZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgWhoHitMe@CScriptThing@@UBE?AV1@XZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgWhoKilledMe@CScriptThing@@UBE?AV1@XZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgWhoKnockedMeOut@CScriptThing@@UBE?AV1@XZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgWhoTalkedToMe@CScriptThing@@UBE?AV1@XZ=_Unused")
#pragma comment(linker, "/alternatename:?SetActivationTriggerStatus@CScriptThing@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetAsUsable@CScriptThing@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetDataString@CScriptThing@@UAEXABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetFriendsWithEverythingFlag@CScriptThing@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetToKillOnLevelUnload@CScriptThing@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?UpdateThingAttachment@CScriptThing@@UAEXXZ=_Unused")
extern "C" void __fastcall Function(void* script);
#pragma comment(linker, "/alternatename:@Function@4=?GoTalkToBeardyBaldy@CV_BeardyBaldyScript@NScript@@QAEXXZ")

static int g_strings, g_terminating, g_asked;
extern "C" void* __fastcall String(const char** string, void*, const char* text, long length) { ++g_strings; CHECK(length == -1); string[0] = text; return string; }
extern "C" void __fastcall StringGone(const char** string) { --g_strings; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@String@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringGone@4")
static void __fastcall Wrong(void*) { printf("unexpected virtual call\n"); exit(1); }

struct Owners { long Count; void (__fastcall* Destroy)(void*); void* Data; }; struct Object { void** Table; bool Alive; }; struct Thing { void* Table; Object* Data; Owners* Count; };
static char g_script[0x80], g_hero[4]; static void* g_gameTable[0x590 / 4]; static void* g_game[1]; static void* g_objectTable[0x130 / 4]; static Object g_objects[2]; static Owners g_owners[2]; static bool g_found[2]; static int g_deleted, g_bases;
static void __fastcall Destroy(void* data) { CHECK(data == &g_objects[0] || data == &g_objects[1]); Log(data == &g_objects[0] ? "man-gone" : "barber-gone"); }
void operator delete(void* block) { ++g_deleted; CHECK((block == &g_owners[0] || block == &g_owners[1]) && ((Owners*)block)->Count == 0); }
extern "C" void __fastcall BaseClass(void*) { ++g_bases; }
extern "C" bool __fastcall IsActiveThreadTerminating(void* script) { Log("ending?"); CHECK(script == g_script); return ++g_asked == g_terminating; }
static Thing* Give(Thing* thing, int n) { thing->Table = 0; thing->Data = g_found[n] ? &g_objects[n] : 0; thing->Count = g_found[n] ? &g_owners[n] : 0; if (g_found[n]) ++g_owners[n].Count; return thing; }
static Thing* __fastcall GetThingWithScriptName(void* game, void*, Thing* result, const char** name) { Log("man"); CHECK(game == g_game && !strcmp(name[0], "BB_BeardyBaldyMan")); return Give(result, 0); }
static void* __fastcall GetHero(void* game) { Log("hero"); CHECK(game == g_game); return g_hero; }
static Thing* __fastcall GetNearestWithDefName(void* game, void*, Thing* result, void* hero, const char** name) { Log("barber"); CHECK(game == g_game && hero == g_hero && !strcmp(name[0], "CREATURE_BOWERSTONE_SLUMS_VILLAGER_FEMALE_BARBER")); return Give(result, 1); }
static void __fastcall MiniMapAddMarker(void* game, void*, const Thing* thing, const char** name) { Log("mark"); CHECK(game == g_game && thing->Data == &g_objects[0] && !strcmp(name[0], "HUD_ORB_QUEST_VIGNETTE")); }
static void __fastcall MiniMapRemoveMarker(void* game, void*, const Thing* thing) { Log("unmark"); CHECK(game == g_game && thing->Data == &g_objects[1]); }
static bool __fastcall IsAlive(Object* object) { Log(object == &g_objects[0] ? "man?" : "barber?"); return object->Alive; }
#pragma comment(linker, "/alternatename:?IsActiveThreadTerminating@CScriptBase@@QAE_NXZ=@IsActiveThreadTerminating@4")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@BaseClass@4")
int main()
{
    int i; for (i = 0; i < 0x590 / 4; ++i) g_gameTable[i] = (void*)Wrong; for (i = 0; i < 0x130 / 4; ++i) g_objectTable[i] = (void*)Wrong; g_objectTable[0x12C / 4] = (void*)IsAlive; g_game[0] = g_gameTable; At<void*>(g_script, 0x40) = g_game;
    g_gameTable[0x120 / 4] = (void*)GetThingWithScriptName; g_gameTable[0x118 / 4] = (void*)GetHero; g_gameTable[0x144 / 4] = (void*)GetNearestWithDefName; g_gameTable[0x578 / 4] = (void*)MiniMapAddMarker; g_gameTable[0x580 / 4] = (void*)MiniMapRemoveMarker;
    for (int k = 0; k < 64; ++k) for (g_terminating = 0; g_terminating < 3; ++g_terminating) {
        bool last = (k & 48) == 0; long others = k >> 4; char expected[200] = "man hero barber "; int asked = 0; bool stop = false; g_asked = g_deleted = g_bases = 0;
        for (i = 0; i < 2; ++i) { g_found[i] = (k >> i & 1) != 0; g_objects[i].Table = g_objectTable; g_objects[i].Alive = (k >> (2 + i) & 1) != 0; g_owners[i].Count = others; g_owners[i].Destroy = Destroy; g_owners[i].Data = &g_objects[i]; }
        for (i = 0; i < 2 && !stop; ++i) if (g_found[i]) { strcat(expected, i ? "barber? " : "man? "); if (g_objects[i].Alive) { strcat(expected, "ending? "); if (++asked == g_terminating) stop = true; else strcat(expected, i ? "unmark " : "mark "); } }
        if (last) { if (g_found[1]) strcat(expected, "barber-gone "); if (g_found[0]) strcat(expected, "man-gone "); }
        Function(g_script); EXPECT(expected); CHECK(g_strings == 0 && g_bases == 2 && g_owners[0].Count == others && g_owners[1].Count == others && g_deleted == (last ? g_found[0] + g_found[1] : 0));
    }
    printf(g_fails ? "00e50650_TEST FAIL\n" : "00e50650_TEST PASS\n");
    return g_fails ? 1 : 0;
}

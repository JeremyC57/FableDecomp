// Behaviour test for 0x00D1E310 NScript::CQ_BreakSiegeScript::CGuardHoldingBandit::Init(): links the row's object; the row and its callees are bound by their linker names.
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@base_dtor@8")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@string_ctor@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@string_dtor@8")
#pragma comment(linker, "/alternatename:@row@8=?Init@CGuardHoldingBandit@CQ_BreakSiegeScript@NScript@@EAEXXZ")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) if (!(x)) { printf("FAIL case %d line %d\n", g_case, __LINE__); return 1; }
static int g_case;
#pragma comment(linker, "/alternatename:??_GCBaseClass@@UAEPAXI@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:??_GCScriptThing@@UAEPAXI@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?DecrementScriptCounter@CScriptThing@@UAEXXZ=@NotCalled@4")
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
#pragma comment(linker, "/alternatename:?IncrementScriptCounter@CScriptThing@@UAEXXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?IsAlive@CScriptThing@@UBE_NXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?IsAwareOfHero@CScriptThing@@UBE_NXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?IsBeingCarriedBy@CScriptThing@@UBE_NABVCCharString@@@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?IsDead@CScriptThing@@UBE_NXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?IsEqualTo@CScriptThing@@MBE_NABV1@@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?IsNull@CScriptThing@@UBE_NXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?IsOpenDoor@CScriptThing@@UBE_NXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?IsSneaking@CScriptThing@@UBE_NXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?IsSummonedCreature@CScriptThing@@UBE_NXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?IsUnconscious@CScriptThing@@UBE_NXZ=@NotCalled@4")
#pragma comment(linker, "/alternatename:?IsUsable@CScriptThing@@UBE_NXZ=@NotCalled@4")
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
#pragma comment(linker, "/alternatename:?SetActivationTriggerStatus@CScriptThing@@UAEX_N@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?SetAsUsable@CScriptThing@@UAEX_N@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?SetDataString@CScriptThing@@UAEXABVCCharString@@@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?SetFriendsWithEverythingFlag@CScriptThing@@UAEX_N@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?SetToKillOnLevelUnload@CScriptThing@@UAEX_N@Z=@NotCalled@4")
#pragma comment(linker, "/alternatename:?UpdateThingAttachment@CScriptThing@@UAEXXZ=@NotCalled@4")
static int g_notcalled; extern "C" void __fastcall NotCalled(void*) { ++g_notcalled; }
#pragma comment(linker, "/alternatename:_thing_table=??_7CScriptThing@@6B@")
extern "C" void* thing_table[];
struct Info { unsigned long count; void (__fastcall* destroy)(void*); void* data; }; struct Thing { void* table; void* data; Info* info; };
static char g_log[32]; static int g_l, g_bad; static void Log(char c) { if (g_l < 31) g_log[g_l++] = c; g_log[g_l] = 0; }
static void* g_iface[2]; static struct { void* table; void* iface; Thing me; void* parent; void* master; } g_bandit; static Info g_mine, g_theirs; static void *g_string, *g_result; static int g_a, g_b;
static void __fastcall Destroy(void* p) { Log('d'); if (p != &g_b) ++g_bad; }
void operator delete(void* p) { Log('i'); if (p != &g_theirs) ++g_bad; }
extern "C" void __fastcall base_dtor(void* t, void*) { Log('b'); if (t != g_result) ++g_bad; }
extern "C" void* __fastcall string_ctor(void* t, void*, const char* text, long length) { Log('c'); g_string = t; if (strcmp(text, "VILLAGE_KNOTHOLEGLADE") || length != -1) ++g_bad; return t; }
extern "C" void __fastcall string_dtor(void* t, void*) { Log('~'); if (t != g_string) ++g_bad; }
static void __fastcall Pushable(void* t, void*, Thing me, unsigned char on) { Log('p'); if (t != g_iface || me.table != thing_table || me.data != &g_a || me.info != g_bandit.me.info || on) ++g_bad; if (me.info) { if (me.info->count != 8) ++g_bad; --me.info->count; } }
static Thing* __fastcall GetThing(void* t, void*, Thing* result, void* name) { Log('g'); if (t != g_iface || name != g_string) ++g_bad; g_result = result; result->table = 0; result->data = &g_b; result->info = g_bandit.master ? &g_theirs : 0; return result; }
static void __fastcall Attach(void* t, void*, const Thing* me, const Thing* village) { Log('a'); if (t != g_iface || me != &g_bandit.me || village != g_result || village->data != &g_b) ++g_bad; }
extern "C" void __fastcall row(void* t, void*); static void __fastcall Other(void*) { Log('?'); }

int main()
{
    static void* table[0xe00 / 4]; for (int i = 0; i < 0xe00 / 4; ++i) table[i] = (void*)Other; table[0xd30 / 4] = (void*)Pushable; table[0x120 / 4] = (void*)GetThing; table[0x7b0 / 4] = (void*)Attach;
    for (int mine = 0; mine < 2; ++mine) for (int theirs = 0; theirs < 3; ++theirs) {
        ++g_case; g_iface[0] = table; g_bandit.table = 0; g_bandit.iface = g_iface; g_bandit.me.table = thing_table; g_bandit.me.data = &g_a; g_bandit.me.info = mine ? &g_mine : 0; g_bandit.parent = 0; g_bandit.master = theirs ? &g_bandit : 0;
        g_mine.count = 7; g_mine.destroy = Destroy; g_mine.data = &g_a; g_theirs.count = theirs; g_theirs.destroy = Destroy; g_theirs.data = &g_b; g_l = g_bad = g_notcalled = 0;
        row(&g_bandit, 0); CHECK(strcmp(g_log, theirs == 1 ? "pcgadib~" : "pcgab~") == 0); CHECK(g_bad == 0 && g_notcalled == 0 && g_mine.count == 7);
        if (theirs == 2) CHECK(g_theirs.count == 1); CHECK(g_bandit.me.data == &g_a);
    }
    puts("00d1e310_TEST PASS");
    return 0;
}

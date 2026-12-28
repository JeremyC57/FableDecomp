// Behaviour test for 0x00D90B30: CQ_HobbeCaveScript::CJamesCommentMarkerAdv::Main() -- the marker that has James say its text when he has stood near it long enough and no hobbe is close and the nymph is dead
// Runs the function from the row's object against a model of it: hobbes near or not, James near or not, the counter past its time or not, the comment accepted or refused, the nymph dead or alive, all changing from
// frame to frame, and the thread ending at each of its first questions. Every text, thing and counted block is given back at every exit.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails, g_runs;
static void Fail(int line, const char* what) { if (++g_fails < 20) printf("line %d, run %d: %s\n", line, g_runs, what); }
#define CHECK(c) do { if (!(c)) Fail(__LINE__, #c); } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static char g_log[4096], g_want[4096];
static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
static void Want(const char* what) { strcat(g_want, what); strcat(g_want, " "); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what no path of the function uses
static void __fastcall Wrong(void*) { printf("unexpected virtual call\n"); exit(1); }
extern "C" void __fastcall Function(void* self);

#pragma comment(linker, "/alternatename:?IsEqualTo@CScriptThing@@MBE_NABV1@@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsNull@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetScriptCounter@CScriptThing@@UAEJXZ=_Unused")
#pragma comment(linker, "/alternatename:?DecrementScriptCounter@CScriptThing@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?IncrementScriptCounter@CScriptThing@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdateThingAttachment@CScriptThing@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?SetToKillOnLevelUnload@CScriptThing@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetActivationTriggerStatus@CScriptThing@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetActivationTriggerStatus@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?SetFriendsWithEverythingFlag@CScriptThing@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetAsUsable@CScriptThing@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsSummonedCreature@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsOpenDoor@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsBeingCarriedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsUsable@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsUnconscious@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsKicked@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgOnCutSceneAnimEvent@CScriptThing@@UBE_NAAVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgOnMoralityChanged@CScriptThing@@UBE_NAAJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgPerformedSuccessfulFlourish@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgPerformedFlourish@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgGetThingsKilled@CScriptThing@@UBE_NAAV?$vector@KV?$allocator@K@std@@@std@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgTalkedToAnyone@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgAttackedWithBareHandsWithoutHittingAnything@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgAttackedWithMeleeWeaponWithoutHittingAnything@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithBareHands@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithBareHands@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithRangedWeapon@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithRangedWeapon@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithMeleeWeapon@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithMeleeWeapon@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgOpenedChest@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyNonAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnySpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitBySpecialAbilityFrom@CScriptThing@@UBE_NW4EHeroAbility@@ABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyNonAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgPerformedAnySpecialAbility@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgPerformedSpecialAbility@CScriptThing@@UBE_NW4EHeroAbility@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgReceivedInventoryItem@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsPresentedWithItem@CScriptThing@@UBE_NAAVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgReceivedMoney@CScriptThing@@UBE_NAAJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgWhoKnockedMeOut@CScriptThing@@UBE?AV1@XZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsKnockedOutBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgHowLongWasExpressionPerformed@CScriptThing@@UBEJXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgWhoExpressedToMe@CScriptThing@@UBE?AV1@XZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgExpressionPerformedTo@CScriptThing@@UBE_NAAVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgWhoTalkedToMe@CScriptThing@@UBE?AV1@XZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsTalkedToBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgWhoHitMe@CScriptThing@@UBE?AV1@XZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithProjectileWeapon@CScriptThing@@UBE_NABVCCharString@@AAM@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithWeapon@CScriptThing@@UBE_NABVCCharString@@0@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithDecapitate@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithFlourish@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsUsedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgWhoKilledMe@CScriptThing@@UBE?AV1@XZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsKilledBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsTriggeredBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsAwareOfHero@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSneaking@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetCurrentScriptPriority@CScriptThing@@UBE?AW4EScriptAIPriority@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetCurrentStateGroupType@CScriptThing@@UBE?AW4EAIStateGroupType@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPThingUniqueID@CScriptThing@@UBE_KXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPThing@CScriptThing@@UBEPAVCThing@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetAngleXY@CScriptThing@@UBEMXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetHomeMapName@CScriptThing@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetCurrentMapName@CScriptThing@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetHomePos@CScriptThing@@UBE?AVC3DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPos@CScriptThing@@UBEABVC3DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetFocalPos@CScriptThing@@UBE?AVC3DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?SetDataString@CScriptThing@@UAEXABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetDataString@CScriptThing@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetDefName@CScriptThing@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetName@CScriptThing@@UBEABVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:??_GCScriptThing@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@ClassEnd@4")
#pragma comment(linker, "/alternatename:?OnInterrupted@CEntityScriptBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnPredicateFail@CEntityScriptBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnPersist@CEntityScriptBase@@UAEXAAVCPersistContext@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Init@CEntityScriptBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:??_GCEntityScriptBase@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??0CScriptThing@@QAE@ABV0@@Z=@ThingCopy@12")
#pragma comment(linker, "/alternatename:??1CEntityScriptBase@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetParentScript@CJamesCommentMarkerAdv@CQ_HobbeCaveScript@NScript@@UBEPAVCScriptBase@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?Init@CJamesCommentMarkerAdv@CQ_HobbeCaveScript@NScript@@EAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:??_GCJamesCommentMarkerAdv@CQ_HobbeCaveScript@NScript@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_GCIsThingAlive@NScript@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?Clone@CIsThingAlive@NScript@@UBEPAVCPredicateBase@2@XZ=_Unused")
#pragma comment(linker, "/alternatename:??RCIsThingAlive@NScript@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:??4CCounter@@QAEAAV0@M@Z=@CounterSet@12")
#pragma comment(linker, "/alternatename:?MakeBanditComment@CQ_HobbeCaveScript@NScript@@QAE_NABVCCharString@@ABVCScriptThing@@@Z=@Comment@16")
#pragma comment(linker, "/alternatename:??OCCounter@@QBE_NM@Z=@CounterPast@12")
#pragma comment(linker, "/alternatename:?IsDistanceBetweenThingsUnder@@YI_NABVCScriptThing@@0M@Z=@Near@12")
#pragma comment(linker, "/alternatename:?pGlobalScriptDef@@3V?$CDefPointer@$$CBVCScriptDef@@@@A=_g_defPointer")
#pragma comment(linker, "/alternatename:?pDSTGame@@3PAVCGameScriptInterfaceBase@@A=_g_gamePointer")
#pragma comment(linker, "/alternatename:?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ=@Terminating@4")
#pragma comment(linker, "/alternatename:?SetPredicate@CEntityScriptBase@@QAEXABVCPredicateBase@NScript@@@Z=@SetPredicate@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@TextEnd@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@TextNew@16")
#pragma comment(linker, "/alternatename:??_GCPredicateBase@NScript@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:@Function@4=?Main@CJamesCommentMarkerAdv@CQ_HobbeCaveScript@NScript@@EAEXXZ")

// what the world is like in a frame: bits of a pattern, two frames long, that comes again and again
enum { HOBBES = 1, NEAR_JAMES = 2, LONG_ENOUGH = 4, ACCEPTED = 8, NYMPH_ALIVE = 16 };
static unsigned g_pattern; static bool Is(int frame, unsigned bit) { return ((g_pattern >> (frame & 1) * 5) & bit) != 0; }
static int g_frame, g_asked, g_terminate; static void* g_table[1024]; static void* g_things_table[79]; static void* g_game[2]; static void* g_other_game[2]; static char g_self[0x40], g_parent[0x80]; static char g_def[0x1000]; static const long FIRST_COUNT = 7770;
extern "C" { void* g_gamePointer; void* g_defPointer; }
static long Time(int frame) { return 40 + frame; }
static long Distance(int frame) { return 300 + frame; }                                                 // the function reads it once, before its loop
static void SetFrame(int frame) { g_frame = frame; At<bool>(g_parent, 0x6B) = Is(frame, HOBBES); At<long>(g_def, 0xCAC) = Time(frame); At<long>(g_def, 0xCC4) = Distance(frame); }
extern "C" bool __fastcall Terminating(const void* self) { CHECK(self == g_self); return g_asked++ == g_terminate; }
static void __fastcall NewFrame(void* game) { CHECK(game == g_game); Log("frame"); SetFrame(g_frame + 1); }

// texts, counted blocks and things: every one that is made has to be given back
static int g_strings, g_things, g_blocks;
struct Text { char* p; };
extern "C" Text* __fastcall TextNew(Text* t, void*, const char* s, long length) { CHECK(length == -1); ++g_strings; t->p = (char*)malloc(strlen(s) + 1); strcpy(t->p, s); return t; }
extern "C" void __fastcall TextEnd(Text* t) { --g_strings; free(t->p); t->p = 0; }
struct Count { long Refs; void (__fastcall* Delete)(void*); void* Data; };
struct Thing { void* table; void* data; Count* info; };
static char g_james[4], g_nymph[4];
static void __fastcall Deleted(void* data) { CHECK(data == g_james || data == g_nymph); --g_blocks; }
static Thing* Give(Thing* result, void* data) { ++g_things; result->table = g_things_table; result->data = data; result->info = (Count*)operator new(sizeof(Count)); result->info->Refs = 1; result->info->Delete = Deleted; result->info->Data = data; ++g_blocks; return result; }
extern "C" void* __fastcall ThingCopy(Thing* t, void*, const Thing* other) { CHECK(other->data == g_james); ++g_things; *t = *other; ++t->info->Refs; return t; }
extern "C" void __fastcall ClassEnd(void*) { --g_things; }                                              // the last step of a thing's end; the predicate's own base has none
static Thing* __fastcall Named(void* game, void*, Thing* result, const Text* name) { CHECK(game == g_game && g_strings == 1); Log(name->p); return Give(result, !strcmp(name->p, "James") ? g_james : g_nymph); }
extern "C" void __fastcall SetPredicate(void* self, void*, void* predicate) { CHECK(self == g_self && At<void*>(predicate, 8) == g_james && At<Count*>(predicate, 0xC)->Refs == 2); Log("predicate"); }

// the counter, the distance, the comment
static void* g_counter; static long g_count;
static long __fastcall WorldFrame(void* game) { CHECK(game == g_other_game); Log("count"); g_counter = 0; return g_count = FIRST_COUNT; }
static bool IsCounter(const void* c) { if (!g_counter) g_counter = (void*)c; return c == g_counter && *(const long*)c == g_count; }
extern "C" bool __fastcall CounterPast(const void* counter, void*, float seconds) { CHECK(IsCounter(counter) && seconds == (float)Time(g_frame)); Log("past?"); return Is(g_frame, LONG_ENOUGH); }
extern "C" void* __fastcall CounterSet(void* counter, void*, float seconds) { CHECK(IsCounter(counter)); if (seconds != 0.0f) CHECK(seconds == (float)(Time(g_frame) - 1)); Log(seconds == 0.0f ? "restart" : "back"); g_count = *(long*)counter = 1000 + g_frame; return counter; }
extern "C" bool __fastcall Near(const void* a, const Thing* b, float distance) { CHECK(a == g_self + 8 && b->data == g_james && distance == (float)Distance(1)); Log("near?"); return Is(g_frame, NEAR_JAMES); }
static Text* __fastcall DataString(void* me, void*, Text* result) { CHECK(me == g_self + 8); return TextNew(result, 0, "line of the marker", -1); }
extern "C" bool __fastcall Comment(void* parent, void*, const Text* line, const Thing* bandit) { CHECK(parent == g_parent && !strcmp(line->p, "line of the marker") && bandit->data == g_james); Log("comment"); return Is(g_frame, ACCEPTED); }
static bool __fastcall Alive(const Thing* thing) { CHECK(thing->data == g_nymph); Log("alive?"); return Is(g_frame, NYMPH_ALIVE); }
static void __fastcall Remove(void* game, void*, const void* thing, bool a, bool b) { CHECK(game == g_game && thing == g_self + 8 && !a && b); Log("remove"); }

// the model
static int g_questions; static bool Stop() { return g_questions++ == g_terminate; }
static void Model()
{
    g_questions = 0; Want("James"); Want("Nymph"); Want("predicate"); Want("frame"); if (Stop()) return;
    Want("count");
    for (int f = 1;; ++f) {
        if (Stop()) return;
        bool near_ = false; if (!Is(f, HOBBES)) { Want("near?"); near_ = Is(f, NEAR_JAMES); }
        if (near_) {
            if (Stop()) return;
            Want("past?"); bool past = Is(f, LONG_ENOUGH), said = false;
            if (past && (Want("alive?"), !Is(f, NYMPH_ALIVE))) { Want("comment"); said = Is(f, ACCEPTED); }
            if (said) { if (Stop()) return; Want("remove"); return; }
            Want("past?"); if (past) { if (Stop()) return; Want("back"); }
        } else { if (Stop()) return; Want("restart"); }
        Want("frame");
    }
}
int main()
{
    int i; for (i = 0; i < 1024; ++i) g_table[i] = (void*)Wrong; for (i = 0; i < 79; ++i) g_things_table[i] = (void*)Wrong;
    g_table[7] = (void*)NewFrame; g_table[72] = (void*)Named; g_table[108] = (void*)Remove; g_table[653] = (void*)WorldFrame; g_things_table[3] = (void*)DataString; g_things_table[75] = (void*)Alive;
    g_game[0] = g_other_game[0] = g_table; g_gamePointer = g_other_game; g_defPointer = g_def;
    for (g_pattern = 0; g_pattern < 1024; ++g_pattern) for (g_terminate = 0; g_terminate < 14; ++g_terminate) {
        ++g_runs; g_log[0] = g_want[0] = 0; g_asked = 0; g_strings = g_things = g_blocks = 0; memset(g_self, 0x5A, sizeof g_self); SetFrame(0);
        At<void*>(g_self, 4) = g_game; At<void*>(g_self, 8) = g_things_table; At<void*>(g_self, 0x14) = g_parent; char before[sizeof g_self]; memcpy(before, g_self, sizeof before);
        Model(); Function(g_self);
        if (strcmp(g_log, g_want)) { Fail(__LINE__, "another order of calls"); if (g_fails < 4) printf("   ran      %s\n   expected %s\n", g_log, g_want); }
        CHECK(g_asked == g_questions && g_strings == 0 && g_things == 0 && g_blocks == 0 && !memcmp(before, g_self, sizeof before));
    }
    printf(g_fails ? "00d90b30_TEST FAIL\n" : "00d90b30_TEST PASS\n");
    return g_fails ? 1 : 0;
}

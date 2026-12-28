// Behaviour test of 0x00EF4320 CMeanBandit::Main, linked with the row's own object: the predicate over Me, the bound hands while the hero is clothed, the stealing and the
// break-off range while he is not, and every way out: at each question whether the thread ends the answer is yes once.
// Every outside function and every virtual slot the row uses is a stand-in that notes what it was given; everything else ends the test. The copy and the end of a script
// thing are the ones in the row's object, so the reference counts below are real.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Row@8=?Main@CMeanBandit@CPersonalScript_EmptyScript@NScript@@EAEXXZ")
#pragma comment(linker, "/alternatename:_g_aliveTable=??_7CIsThingAlive@NScript@@6B@")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@ClassEnd@8")
#pragma comment(linker, "/alternatename:??1CIsThingAlive@NScript@@UAE@XZ=@AliveEnd@8")
#pragma comment(linker, "/alternatename:?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ=@Terminating@8")
#pragma comment(linker, "/alternatename:?SetPredicate@CEntityScriptBase@@QAEXABVCPredicateBase@NScript@@@Z=@SetPredicate@12")
#pragma comment(linker, "/alternatename:??1CEntityScriptBase@@UAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??RCIsThingAlive@NScript@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCBaseClass@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCEntityScriptBase@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCIsThingAlive@NScript@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCMeanBandit@CPersonalScript_EmptyScript@NScript@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCScriptThing@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Clone@CIsThingAlive@NScript@@UBEPAVCPredicateBase@2@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?DecrementScriptCounter@CScriptThing@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetActivationTriggerStatus@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetAngleXY@CScriptThing@@UBEMXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetCurrentMapName@CScriptThing@@UBE?AVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetCurrentScriptPriority@CScriptThing@@UBE?AW4EScriptAIPriority@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetCurrentStateGroupType@CScriptThing@@UBE?AW4EAIStateGroupType@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetDataString@CScriptThing@@UBE?AVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetDefName@CScriptThing@@UBE?AVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetFocalPos@CScriptThing@@UBE?AVC3DVector@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetHomeMapName@CScriptThing@@UBE?AVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetHomePos@CScriptThing@@UBE?AVC3DVector@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetName@CScriptThing@@UBEABVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetPThing@CScriptThing@@UBEPAVCThing@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetPThingUniqueID@CScriptThing@@UBE_KXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetParentScript@CMeanBandit@CPersonalScript_EmptyScript@NScript@@UBEPAVCScriptBase@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetPos@CScriptThing@@UBEABVC3DVector@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetScriptCounter@CScriptThing@@UAEJXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IncrementScriptCounter@CScriptThing@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Init@CEntityScriptBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Init@CMeanBandit@CPersonalScript_EmptyScript@NScript@@EAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsAlive@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsAwareOfHero@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsBeingCarriedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsDead@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsEqualTo@CScriptThing@@MBE_NABV1@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsNull@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsOpenDoor@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsSneaking@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsSummonedCreature@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsUnconscious@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsUsable@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgAttackedWithBareHandsWithoutHittingAnything@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgAttackedWithMeleeWeaponWithoutHittingAnything@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgExpressionPerformedTo@CScriptThing@@UBE_NAAVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgGetThingsKilled@CScriptThing@@UBE_NAAV?$vector@KV?$allocator@K@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithBareHands@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithMeleeWeapon@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithRangedWeapon@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithBareHands@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithMeleeWeapon@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithRangedWeapon@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgHowLongWasExpressionPerformed@CScriptThing@@UBEJXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyNonAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnySpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitBySpecialAbilityFrom@CScriptThing@@UBE_NW4EHeroAbility@@ABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithDecapitate@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithFlourish@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithProjectileWeapon@CScriptThing@@UBE_NABVCCharString@@AAM@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithWeapon@CScriptThing@@UBE_NABVCCharString@@0@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsKicked@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsKilledBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsKnockedOutBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsPresentedWithItem@CScriptThing@@UBE_NAAVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsTalkedToBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsTriggeredBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsUsedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgOnCutSceneAnimEvent@CScriptThing@@UBE_NAAVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgOnMoralityChanged@CScriptThing@@UBE_NAAJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgOpenedChest@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyNonAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgPerformedAnySpecialAbility@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgPerformedFlourish@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgPerformedSpecialAbility@CScriptThing@@UBE_NW4EHeroAbility@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgPerformedSuccessfulFlourish@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgReceivedInventoryItem@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgReceivedMoney@CScriptThing@@UBE_NAAJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgTalkedToAnyone@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgWhoExpressedToMe@CScriptThing@@UBE?AV1@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgWhoHitMe@CScriptThing@@UBE?AV1@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgWhoKilledMe@CScriptThing@@UBE?AV1@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgWhoKnockedMeOut@CScriptThing@@UBE?AV1@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgWhoTalkedToMe@CScriptThing@@UBE?AV1@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?OnInterrupted@CEntityScriptBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?OnInterrupted@CMeanBandit@CPersonalScript_EmptyScript@NScript@@EAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?OnPersist@CEntityScriptBase@@UAEXAAVCPersistContext@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?OnPredicateFail@CEntityScriptBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SetActivationTriggerStatus@CScriptThing@@UAEX_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetAsUsable@CScriptThing@@UAEX_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetDataString@CScriptThing@@UAEXABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetFriendsWithEverythingFlag@CScriptThing@@UAEX_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetToKillOnLevelUnload@CScriptThing@@UAEX_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?UpdateThingAttachment@CScriptThing@@UAEXXZ=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Block { long Count; void (__fastcall* Delete)(void*); void* Data; };                      // engine/CCountedPointer.h
struct Thing { void* Table; const char* Data; Block* Info; };                                    // engine/CScriptThing.h, 12 bytes; Data: here the name
struct Alive { void* Table; Thing Who; };                                                        // engine/CIsThingAlive.h, 16 bytes
static char g_log[4096];
static void Log(const char* text) { if (std::strlen(g_log) + std::strlen(text) < sizeof g_log) std::strcat(g_log, text); else Unexpected(); }
void* operator new(unsigned int) { Unexpected(); return 0; }
void operator delete(void*) { Unexpected(); }
static void __fastcall Die(void*) { Unexpected(); }                                              // the script holds Me: no copy is the last one
static Block g_me;
static union { unsigned char Raw[0x1C]; void* Align; } g_self;
static Thing* Me() { return reinterpret_cast<Thing*>(g_self.Raw + 8); }
static bool Copy(const Thing* t) { return t != Me() && t->Data == Me()->Data && t->Info == &g_me; }
static void Drop(Thing* t) { --t->Info->Count; t->Info = 0; }                                    // a thing given by value is ended by the function that takes it
extern "C" void __fastcall ClassEnd(void*, int) { }
// the predicate
extern "C" void* g_aliveTable[]; static int g_alive;
extern "C" void __fastcall SetPredicate(void* self, int, const Alive* p)
{
    if (self != g_self.Raw || p->Table != g_aliveTable || !Copy(&p->Who) || g_me.Count != 2) Unexpected(); ++g_alive; Log("P");
}
extern "C" void __fastcall AliveEnd(Alive* a, int) { if (!Copy(&a->Who) || g_alive != 1) Unexpected(); Drop(&a->Who); --g_alive; Log("p"); }
// the thread and the game
static void* g_gameTable[830]; static void** g_game = g_gameTable;
static int g_checks, g_stopAt, g_frames, g_nakedFrom, g_nakedTo;
extern "C" bool __fastcall Terminating(void* self, int) { if (self != g_self.Raw) Unexpected(); return ++g_checks == g_stopAt; }
static void Game(const void* g) { if (g != &g_game || g_alive) Unexpected(); }
static void __fastcall Trap(void*) { Unexpected(); }
static void __fastcall Frame(void* g) { Game(g); if (++g_frames > 60) Unexpected(); Log("F"); }  // 60: a loop that never ends
static bool __fastcall Naked(void* g) { Game(g); return g_frames >= g_nakedFrom && g_frames < g_nakedTo; }
static void __fastcall Hands(void* g, int, const Thing* t, int bound) { Game(g); if (t != Me()) Unexpected(); Log((bound & 0xFF) ? "B" : "b"); }
static void __fastcall Steal(void* g, int, Thing t, int on) { Game(g); if (!Copy(&t) || !(on & 0xFF)) Unexpected(); Drop(&t); Log("S"); }
static void __fastcall Range(void* g, int, Thing t, float range) { Game(g); if (!Copy(&t) || range != 0.0f) Unexpected(); Drop(&t); Log("R"); }
static void __fastcall StealEnd(void* g, int, Thing t) { Game(g); if (!Copy(&t)) Unexpected(); Drop(&t); Log("s"); }
static void __fastcall RangeEnd(void* g, int, Thing t) { Game(g); if (!Copy(&t)) Unexpected(); Drop(&t); Log("r"); }
extern "C" void __fastcall Row(void*, int);
static bool Go(int nakedFrom, int nakedTo, int stopAt, const char* want)
{
    g_log[0] = 0; g_alive = g_checks = g_frames = 0; g_stopAt = stopAt; g_nakedFrom = nakedFrom; g_nakedTo = nakedTo;
    g_me.Count = 1; g_me.Delete = &Die; g_me.Data = &g_me; std::memset(g_self.Raw, 0xCC, sizeof g_self.Raw);
    *reinterpret_cast<void**>(g_self.Raw + 4) = &g_game; Me()->Data = "Me"; Me()->Info = &g_me;
    Row(g_self.Raw, 0);
    if (!std::strcmp(g_log, want) && g_checks == stopAt && g_me.Count == 1 && !g_alive) return true;
    std::printf("00ef4320_TEST FAIL stop %d: %s, not %s; Me %ld\n", stopAt, g_log, want, g_me.Count); return false;
}
int main()
{
    int i; for (i = 0; i < 830; ++i) g_gameTable[i] = reinterpret_cast<void*>(&Trap);
    g_gameTable[7] = reinterpret_cast<void*>(&Frame); g_gameTable[188] = reinterpret_cast<void*>(&Naked); g_gameTable[494] = reinterpret_cast<void*>(&Hands);
    g_gameTable[817] = reinterpret_cast<void*>(&Range); g_gameTable[819] = reinterpret_cast<void*>(&RangeEnd);
    g_gameTable[820] = reinterpret_cast<void*>(&Steal); g_gameTable[822] = reinterpret_cast<void*>(&StealEnd);
    // The hero is unclothed from frame 3 up to frame 5. Questions: after the first frame, at the head of the loop, after each frame of a wait, after a wait.
    static const char* const part[] = { "PpF", "PpF", "PpFBF", "PpFBFF", "PpFBFF", "PpFBFFbSRF", "PpFBFFbSRFF", "PpFBFFbSRFF", "PpFBFFbSRFFsrF", "PpFBFFbSRFFsrFBF" };
    for (i = 0; i < 10; ++i) if (!Go(3, 5, i + 1, part[i])) return 1;
    if (!Go(100, 200, 6, "PpFBFFFF")) return 1;                                                   // never unclothed: he stays bound
    if (!Go(0, 3, 7, "PpFBbSRFFsrF")) return 1;                                                   // unclothed from the start: the first wait has no frame
    if (!Go(0, 0, 3, "PpFBF")) return 1;
    std::printf("00ef4320_TEST PASS\n");
    return 0;
}

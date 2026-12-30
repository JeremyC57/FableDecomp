// Behaviour test of 0x00EC5DE0 NScript::CV_SickChildScript::CSickChild::Main(), linked with the row's own object.
// Every function outside and every virtual slot the row uses is a stand-in that writes its name and what it was given into a log and gives back the answer
// of the scenario; anything else ends the test. `F` = one frame passes (NewScriptFrame), `?` = the question whether the thread ends.
// The logs below were written down from runs of the row itself, whose bytes are those of Fable.exe: they hold the row to what retail does.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??0CBaseObject@@IAE@XZ=@Same@8")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@TextStart@16")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@TextNone@8")
#pragma comment(linker, "/alternatename:??0CScriptGameResourceObjectMovieBase@@QAE@XZ=@HandleStart@8")
#pragma comment(linker, "/alternatename:??0CScriptThing@@QAE@ABV0@@Z=@ThingCopy@12")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@Nothing@8")
#pragma comment(linker, "/alternatename:??1CBaseObject@@MAE@XZ=@Nothing@8")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@TextEnd@8")
#pragma comment(linker, "/alternatename:??1CScriptGameResourceObjectMovieBase@@UAE@XZ=@HandleEnd@8")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@TextAssign@12")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@PBDABV0@@Z=@TextPlusChars@12")
#pragma comment(linker, "/alternatename:?ClearAllActionsIncludingLoopingAnimations@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=@E1@8")
#pragma comment(linker, "/alternatename:?GDefaultToUsingPhysicsInCutsceneAnimations@NGlobalConsole@@3_NA=_g_physics")
#pragma comment(linker, "/alternatename:?GFIntToCharString@@YI?AVCCharString@@J@Z=@TextOfLong@8")
#pragma comment(linker, "/alternatename:?GetScriptThing@CScriptGameResourceObjectScriptedThingBase@@UBE?AVCScriptThing@@XZ=@GetScriptThing@12")
#pragma comment(linker, "/alternatename:?GetString@CDefString@@QBE?AVCCharString@@XZ=@DefinitionText@12")
#pragma comment(linker, "/alternatename:?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ=@Terminating@8")
#pragma comment(linker, "/alternatename:?IsDistanceBetweenThingsUnder@@YI_NABVCScriptThing@@0M@Z=@E2@12")
#pragma comment(linker, "/alternatename:?IsPerformingScriptTask@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ=@E3@8")
#pragma comment(linker, "/alternatename:?IsValid@CScriptGameResourceObjectScriptedThingBase@@QBE_NXZ=@IsValid@8")
#pragma comment(linker, "/alternatename:?PlayLoopingAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@J_N111111@Z=@E4@44")
#pragma comment(linker, "/alternatename:?Release@CScriptGameResourceObjectScriptedThingBase@@QAEXXZ=@HandleRelease@8")
#pragma comment(linker, "/alternatename:?SetPredicate@CEntityScriptBase@@QAEXABVCPredicateBase@NScript@@@Z=@SetPredicate@12")
#pragma comment(linker, "/alternatename:?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDW4ETextGroupSelectionMethod@@_N33@Z=@E5@32")
#pragma comment(linker, "/alternatename:?pDSTGame@@3PAVCGameScriptInterfaceBase@@A=_g_dstGame")
#pragma comment(linker, "/alternatename:?pGlobalScriptDef@@3V?$CDefPointer@$$CBVCScriptDef@@@@A=_g_def")
#pragma comment(linker, "/alternatename:??1CEntityScriptBase@@UAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??RCIsThingAlive@NScript@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCEntityScriptBase@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCIsThingAlive@NScript@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCPredicateBase@NScript@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCScriptGameResourceObjectBase@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCScriptThing@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCSickChild@CV_SickChildScript@NScript@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?AskHeroQuestion@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDABVCCharString@@22_N3@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ClearAllActions@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ClearCommands@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Clone@CIsThingAlive@NScript@@UBEPAVCPredicateBase@2@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Converse@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@PBD@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?DecrementScriptCounter@CScriptThing@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?DropGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?FireProjectileWeaponAtTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?FollowPreCalculatedRoute@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@W4EScriptEntityMoveType@@_N2@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?FollowThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@M_N@Z=_Unexpected")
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
#pragma comment(linker, "/alternatename:?GetParentScript@CSickChild@CV_SickChildScript@NScript@@UBEPAVCScriptBase@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetPos@CScriptThing@@UBEABVC3DVector@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetScriptCounter@CScriptThing@@UAEJXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IncrementScriptCounter@CScriptThing@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Init@CEntityScriptBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Init@CSickChild@CV_SickChildScript@NScript@@EAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsAlive@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsAwareOfHero@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsBeingCarriedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsDead@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsEqualTo@CScriptThing@@MBE_NABV1@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsFollowActionRunning@CScriptGameResourceObjectScriptedThingBase@@UBE_NABVCScriptThing@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsNull@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsOpenDoor@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsSneaking@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsSummonedCreature@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsUnconscious@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsUsable@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MoveToAndPickUpGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXAAVCScriptThing@@W4EScriptEntityMoveType@@_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MoveToPosition@CScriptGameResourceObjectScriptedThingBase@@UAEXABVC3DVector@@MW4EScriptEntityMoveType@@_N2@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MoveToThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@MW4EScriptEntityMoveType@@_N222@Z=_Unexpected")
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
#pragma comment(linker, "/alternatename:?OnPersist@CEntityScriptBase@@UAEXAAVCPersistContext@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?OnPredicateFail@CEntityScriptBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?PerformExpression@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@ABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?PlayAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@_N111111@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?PlayCombatAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@_N11111@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetActivationTriggerStatus@CScriptThing@@UAEX_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetAsUsable@CScriptThing@@UAEX_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetDataString@CScriptThing@@UAEXABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetFriendsWithEverythingFlag@CScriptThing@@UAEX_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetToKillOnLevelUnload@CScriptThing@@UAEX_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@KW4ETextGroupSelectionMethod@@_N22@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?StopFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SummonerLightningOrbAttackTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?UnsheatheWeapons@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?UpdateThingAttachment@CScriptThing@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Validate@CBaseObject@@UBEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Validate@CScriptGameResourceObjectScriptedThingBase@@MBEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Wait@CScriptGameResourceObjectScriptedThingBase@@UAEXM@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?WaitForEntityToFinishPerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?WaitWhilePerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:@Row@8=?Main@CSickChild@CV_SickChildScript@NScript@@EAEXXZ")
#pragma comment(linker, "/alternatename:_g_aliveTable=??_7CIsThingAlive@NScript@@6B@")
#pragma comment(linker, "/alternatename:_g_consciousTable=_g_zero")

extern "C" void __cdecl Unexpected();
struct Chars { const char* Text; long Length; };                                                 // fable_string.h: the characters and their number stand first in the string data
struct Str { Chars* Data; };                                                                     // CCharString, 4 bytes; 0 = the empty text
struct Vec { float X, Y, Z; };                                                                   // engine/C3DVector.h
struct Block { long Count; void (__fastcall* Delete)(void*); void* Data; };                      // engine/CCountedPointer.h
struct Impl { void** Table; const char* Name; };                                                 // what a thing or a handle points to
struct Thing { void** Table; Impl* Data; Block* Info; };                                         // engine/CScriptThing.h, 12 bytes
struct Handle { void** Table; long References; Impl* Data; Block* Info; };                       // the scripted-thing and movie handles, 16 bytes
struct Rule { const char* Name; int From, To; long Value; };                                     // the answers number From to To to the question Name
static char g_log[20000]; static int g_logEnd;
static void Stop() { exit(2); }
static void Log(const char* text) { int n = (int)strlen(text); if (g_logEnd + n >= (int)sizeof g_log) Unexpected(); strcpy(g_log + g_logEnd, text); g_logEnd += n; }
extern "C" void __cdecl Unexpected() { printf("00ec5de0_TEST FAIL unexpected call after: %s\n", g_logEnd > 300 ? g_log + g_logEnd - 300 : g_log); Stop(); }
static void LogLong(long v) { char b[20]; sprintf(b, "%ld", v); Log(b); }
static void LogFloat(float v) { char b[40]; sprintf(b, "%.9g", v); Log(b); }
static Chars g_chars[60]; static int g_charsUsed;
static void Set(Str* s, const char* text) { int i; if (!*text) { s->Data = 0; return; } for (i = 0; i < g_charsUsed; ++i) if (!strcmp(g_chars[i].Text, text)) { s->Data = &g_chars[i]; return; } if (g_charsUsed == 60) Unexpected(); g_chars[g_charsUsed].Text = strcpy((char*)malloc(strlen(text) + 1), text); g_chars[g_charsUsed].Length = (long)strlen(text); s->Data = &g_chars[g_charsUsed++]; }
static const char* Text(const Str& s) { return s.Data ? s.Data->Text : ""; }
static void LogText(const char* t) { Log("'"); Log(t); Log("'"); }
static void LogBool(int v) { v &= 0xFF; if (v > 1) LogLong(v); else Log(v ? "true" : "false"); }
static void LogColour(unsigned long v) { char b[20]; sprintf(b, "#%08lx", v); Log(b); }
static void LogVec(const Vec& v) { LogFloat(v.X); Log("/"); LogFloat(v.Y); Log("/"); LogFloat(v.Z); }
static void* g_gameTable[918]; static void* g_thingTable[79]; static void* g_handleTable[30];
extern "C" { void** g_game = g_gameTable; void* g_dstGame = &g_game; bool g_physics; Vec g_nullCoord; Str g_nullText = { 0 }; int g_zero[64]; extern void* g_aliveTable[]; extern void* g_consciousTable[]; }
static union { unsigned char Raw[0x100]; void* Align; } g_self; static unsigned char g_parent[0x200], g_master[0x100], g_defData[0x1000]; extern "C" { void* g_def[2] = { g_defData, 0 }; }
static Block g_things, g_handle, g_movie; static Impl g_impl[40]; static int g_impls, g_strings, g_frames, g_checks, g_stopAt; static void* g_places[20]; static int g_placed;
static const Rule* g_rules; static int g_ruleCount; static struct { const char* Name; int Asked; } g_asked[60]; static int g_askedCount;
static void __fastcall Die(void*) { Unexpected(); }                                              // the test holds one reference to everything: no release is the last one
static Impl* Find(const char* name) { int i; for (i = 0; i < g_impls; ++i) if (!strcmp(g_impl[i].Name, name)) return &g_impl[i]; if (g_impls == 40) Unexpected(); g_impl[g_impls].Table = g_thingTable; g_impl[g_impls].Name = name; return &g_impl[g_impls++]; }
static void Make(Thing* t, const char* name) { t->Table = g_thingTable; t->Data = Find(name); t->Info = &g_things; ++g_things.Count; }
static void Drop(Thing* t) { if (t->Info) --t->Info->Count; t->Info = 0; t->Data = 0; }          // a thing given by value is ended by the function that takes it
static Impl g_bound; static Handle g_handlePool[4]; static Thing g_pool[16]; static unsigned char g_heap[4000]; static int g_heapEnd, g_heapLive;                  // a spawned function may hold things: it is counted where it lies
static long Held(const Block* b) { long n = 0; int i; for (i = 0; i < (int)sizeof g_self.Raw; i += 4) n += *(Block**)(g_self.Raw + i) == b; for (i = 0; i < (int)sizeof g_parent; i += 4) n += *(Block**)(g_parent + i) == b; for (i = 0; i < 16; ++i) n += g_pool[i].Info == b; for (i = 0; i < 4; ++i) n += g_handlePool[i].Info == b; for (i = 0; i < g_heapEnd; i += 4) n += *(Block**)(g_heap + i) == b; return n; }
static void* Hero() { static Thing hero; Make(&hero, "Hero"); --g_things.Count; return &hero; }
static void LogThing(const Thing* t) { Log(t->Data ? t->Data->Name : "none"); }
static void LogPlace(const void* p) { int i; if (!p) { Log("0"); return; } if (p == g_parent || p == g_self.Raw || p == g_master) { Log(p == g_parent ? "parent" : p == g_master ? "master" : "script"); return; } for (i = 0; i < g_placed && g_places[i] != p; ++i) { } if (i == 20) Unexpected(); if (i == g_placed) g_places[g_placed++] = (void*)p; Log("&"); LogLong(i); }
static long Answer(const char* name, long usual)
{
    int i, n; for (i = 0; i < g_askedCount && strcmp(g_asked[i].Name, name); ++i) { }
    if (i == 60) Unexpected(); if (i == g_askedCount) { g_asked[i].Name = name; g_asked[i].Asked = 0; ++g_askedCount; }
    n = ++g_asked[i].Asked; for (i = 0; i < g_ruleCount; ++i) if (!strcmp(g_rules[i].Name, name) && n >= g_rules[i].From && n <= g_rules[i].To) return g_rules[i].Value;
    return usual;
}
static unsigned char g_before[sizeof g_parent + sizeof g_self.Raw + sizeof g_master];
static void Put(const char* where, long value)
{
    char* end; long at = strtol(where + 2, &end, 16); int n = *end == 'l' ? 4 : 1; unsigned char* old = g_before + (where[0] == 'P' ? 0 : where[0] == 'S' ? sizeof g_parent : sizeof g_parent + sizeof g_self.Raw);
    if (*end == 'v') {                                                                            // "P+54v": a vector of value & 15 things with room for value >> 4
        static const char* const names[] = { "one", "two", "three", "four", "five" }; int k; Thing** v = (Thing**)((where[0] == 'P' ? g_parent : g_self.Raw) + at); for (k = 0; k < (value & 15); ++k) Make(&g_pool[k], names[k]);
        v[0] = g_pool; v[1] = g_pool + (value & 15); v[2] = g_pool + (value >> 4); memcpy(old + at, v, 12); return;
    }
    if (*end == 'q') { unsigned char** v = (unsigned char**)(g_defData + at); v[0] = g_defData + 0xC00; v[1] = v[2] = v[0] + 4 * value; return; }   // "D+744q": a vector of so many texts in the definition
    if (*end == 't') { Make((Thing*)(g_self.Raw + at), "Exit"); memcpy(old + at, g_self.Raw + at, 12); return; }                      // "S+1ct": the thing Exit
    if (*end == 'k') { Handle* h = (Handle*)(g_parent + at); g_bound.Table = g_handleTable; h->Table = g_handleTable; h->Data = &g_bound; h->Info = &g_handle; ++g_handle.Count; memcpy(old + at, h, 16); return; }   // "P+58k": a handle that holds something
    if (*end == 'h') { Handle** v = (Handle**)(g_parent + at); v[0] = g_handlePool; v[1] = v[2] = g_handlePool + value; memcpy(old + at, v, 12); return; }   // "P+7ch": a vector of so many empty handles
    memcpy((where[0] == 'P' ? g_parent : where[0] == 'S' ? g_self.Raw : where[0] == 'M' ? g_master : g_defData) + at, &value, n); if (where[0] != 'D') memcpy(old + at, &value, n);
}
static void Later() { int i; for (i = 0; i < g_ruleCount; ++i) if (g_rules[i].Name[1] == '+' && g_rules[i].From == g_frames) Put(g_rules[i].Name, g_rules[i].Value); }   // "P+4b": the byte +0x4b of the parent script is set in frame From ("S" the script itself, "M" the master data, "D" the definition; an l behind it: a long)
static void Begin(const char* what, const void* on) { if (on) { const Impl* d = (const Impl*)on; if (d >= g_impl && d < g_impl + 40) Log(d->Name); else if (*(void***)on == g_thingTable) LogThing((const Thing*)on); else LogPlace(on); Log("."); } Log(what); Log("("); }
static void End() { Log(") "); }
static void Bind(void* handle, Block* block) { Handle* h = (Handle*)handle; if (!h->Table) h->Table = g_handleTable; if (h->Info) Unexpected(); g_bound.Table = g_handleTable; h->Data = &g_bound; h->Info = block; ++block->Count; }
// the map of a cut scene's cast: name -> handle; its header block {.., count at +4} is the row's own
static struct { const char* Name; Handle H; } g_cast[4]; static int g_castSize;
static void* MapAt(void* map, const char* name) { int i; for (i = 0; i < g_castSize && strcmp(g_cast[i].Name, name); ++i) { } if (i == 4) Unexpected(); if (i == g_castSize) { memset(&g_cast[i], 0, sizeof g_cast[i]); g_cast[i].Name = name; ++g_castSize; ++((long*)map)[1]; } return &g_cast[i].H; }
static void MapEnd() { int i; for (i = 0; i < g_castSize; ++i) if (g_cast[i].H.Info) --g_cast[i].H.Info->Count; g_castSize = 0; }
// a spawned function (engine/CSpawnedFunc.h): the member function at +0x34, its object at +0x38; one with an argument holds the thing at +0x3c. The first kind is run at once
static void Spawn(char* f, bool plain) { --g_heapLive; if (plain) { Log("runs "); (*(void (__fastcall**)(void*, int))(f + 0x34))(*(void**)(f + 0x38), 0); return; } Log("on "); LogPlace(*(void**)(f + 0x38)); Log(" with "); LogThing((Thing*)(f + 0x3c)); Log(" "); }
extern "C" {
void* __fastcall TextStart(Str* s, int, const char* text, long length) { if (length != -1) Unexpected(); Set(s, text); ++g_strings; return s; }
void* __fastcall TextCopy(Str* s, int, const Str* other) { s->Data = other->Data; ++g_strings; return s; }
void* __fastcall TextNone(Str* s, int) { s->Data = 0; ++g_strings; return s; }
void __fastcall TextEnd(Str*, int) { --g_strings; }
void* __fastcall TextAssign(Str* s, int, const Str* other) { s->Data = other->Data; return s; }
void* __fastcall TextSet(Str* s, int, const char* text) { Set(s, text); return s; }
const char* __fastcall TextChars(const Str* s, int) { return Text(*s); }
void* __fastcall TextPlus(Str* result, const Str* a, const Str* b) { char t[200]; strcpy(t, Text(*a)); strcat(t, Text(*b)); Set(result, t); ++g_strings; return result; }
void* __fastcall TextPlusChars(Str* result, const char* a, const Str* b) { char t[200]; strcpy(t, a); strcat(t, Text(*b)); Set(result, t); ++g_strings; return result; }
void* __fastcall TextOfLong(Str* result, long v) { char t[20]; sprintf(t, "%ld", v); Set(result, t); ++g_strings; return result; }
long __fastcall CompareChars(const char* a, const char* b) { return strcmp(a, b); }
void* __fastcall DefinitionText(const void* s, int, Str* result) { char t[20]; sprintf(t, "D+%x", (int)((const unsigned char*)s - g_defData)); Set(result, t); ++g_strings; return result; }
void __fastcall Nothing(void*, int) { }
void* __fastcall Same(void* p, int) { return p; }
void* __fastcall SameOf(void* p, int, const void*) { return p; }
void* __fastcall ThingCopy(Thing* t, int, const Thing* other) { t->Table = g_thingTable; t->Data = other->Data; t->Info = other->Info; if (t->Info) ++t->Info->Count; return t; }
void* __fastcall ThingAssign(Thing* t, int, const Thing* other) { if (other->Info) ++other->Info->Count; if (t->Info) --t->Info->Count; t->Data = other->Data; t->Info = other->Info; return t; }
void* __fastcall ThingNone(Thing* t, int) { t->Table = g_thingTable; t->Data = 0; t->Info = 0; return t; }
void __fastcall ThingEnd(Thing* t, int) { Drop(t); }
void* __fastcall ThingDelete(Thing* t, int, int flags) { if (flags & 1) Unexpected(); Drop(t); return t; }                // slot 0, as a vector ends its things
void* __fastcall HandleStart(Handle* h, int) { h->Table = g_handleTable; h->Data = 0; h->Info = 0; return h; }
void* __fastcall HandleCopy(Handle* h, int, const Handle* other) { h->Table = g_handleTable; h->Data = other->Data; h->Info = other->Info; if (h->Info) ++h->Info->Count; return h; }
void* __fastcall HandleAssign(Handle* h, int, const Handle* other) { if (other->Info) ++other->Info->Count; if (h->Info) --h->Info->Count; h->Data = other->Data; h->Info = other->Info; return h; }
void __fastcall HandleEnd(Handle* h, int) { if (h->Info) --h->Info->Count; }
void __fastcall PointerEnd(Handle* h, int) { if (((Block**)h)[1]) --((Block**)h)[1]->Count; }
bool __fastcall IsValid(const Handle* h, int) { Begin("IsValid", h); End(); return Answer("IsValid", h->Data != 0) != 0; }
void __fastcall HandleRelease(Handle* h, int) { Begin("Release", h); End(); if (h->Info) --h->Info->Count; h->Data = 0; h->Info = 0; }
void* __fastcall GetScriptThing(const Handle* h, int, Thing* result) { Begin("GetScriptThing", h); End(); Make(result, "Scripted"); return result; }
bool __fastcall Terminating(void* self, int) { if (self != g_self.Raw) Unexpected(); Log("? "); return ++g_checks == g_stopAt; }
void __fastcall SetPredicate(void* self, int, void** p)                                          // the tables stand in front of the things: And And Alive thing Alive thing ..
{
    int tables = 0; if (self != g_self.Raw) Unexpected(); Log("Predicate(");
    while (p[tables] != (void*)g_thingTable && p[tables] != 0 && tables < 8 && (void**)p[tables] != g_aliveTable && (void**)p[tables] != g_consciousTable) ++tables;
    for (p += tables; ; p += 4) { Log((void**)p[0] == g_consciousTable ? "conscious " : (void**)p[0] == g_aliveTable ? "alive " : "other "); LogThing((Thing*)(p + 1)); if (!tables--) break; Log(", "); }
    End();
}
void __fastcall PredicateEnd(void** p, int) { Thing* t = (Thing*)(p + 1); Drop(t); }
}
void* operator new(unsigned int size) { unsigned* p = (unsigned*)(g_heap + g_heapEnd); size = (size + 7) & ~7; g_heapEnd += size + 8; if (g_heapEnd > (int)sizeof g_heap) Unexpected(); *p = size; ++g_heapLive; return p + 2; }
void operator delete(void* p) { if (!p) return; if (p < (void*)g_heap || p >= (void*)(g_heap + g_heapEnd)) Unexpected(); memset(p, 0, ((unsigned*)p)[-2]); --g_heapLive; }
static void __fastcall G7(void* self, int) { if (self != &g_game) Unexpected(); Log("F "); if (++g_frames > 400) Unexpected(); Later(); }
static bool __fastcall G8(void* self, int, const Thing& a0, void* a1, long a2) { if (self != &g_game) Unexpected(); Begin("StartScriptingEntity", 0); LogThing(&a0); Log(", "); LogPlace(a1); Log(", "); LogLong(a2); End(); if (!Answer("StartScriptingEntity", 1)) return false; Bind(a1, &g_handle); return true; }
static bool __fastcall G10(void* self, int) { if (self != &g_game) Unexpected(); Begin("IsActiveThreadTerminating", 0); End(); return Answer("IsActiveThreadTerminating", 0) != 0; }
static void* __fastcall G70(void* self, int) { if (self != &g_game) Unexpected(); Begin("GetHero", 0); End(); return Hero(); }
static void* __fastcall G72(void* self, int, void* result, const Str& a0) { if (self != &g_game) Unexpected(); Begin("GetThingWithScriptName", 0); LogText(Text(a0)); End(); Make((Thing*)result, Text(a0)); return result; }
static long __fastcall G87(void* self, int) { if (self != &g_game) Unexpected(); Begin("RegisterTimer", 0); End(); return Answer("RegisterTimer", 0); }
static void __fastcall G88(void* self, int, long a0) { if (self != &g_game) Unexpected(); Begin("DeregisterTimer", 0); LogLong(a0); End(); }
static void __fastcall G89(void* self, int, long a0, long a1) { if (self != &g_game) Unexpected(); Begin("SetTimer", 0); LogLong(a0); Log(", "); LogLong(a1); End(); }
static long __fastcall G90(void* self, int, long a0) { if (self != &g_game) Unexpected(); Begin("GetTimer", 0); LogLong(a0); End(); return Answer("GetTimer", 0); }
static float __fastcall G264(void* self, int, const Thing& a0) { if (self != &g_game) Unexpected(); Begin("GetHealth", 0); LogThing(&a0); End(); return (float)Answer("GetHealth", 10); }
static bool __fastcall G358(void* self, int, const Str& a0) { if (self != &g_game) Unexpected(); Begin("TextEntryExists", 0); LogText(Text(a0)); End(); return Answer("TextEntryExists", 0) != 0; }
static long __fastcall G364(void* self, int, const Thing& a0, int a1, int a2) { if (self != &g_game) Unexpected(); Begin("AddNewConversation", 0); LogThing(&a0); Log(", "); LogBool(a1); Log(", "); LogBool(a2); End(); return Answer("AddNewConversation", 0); }
static void __fastcall G365(void* self, int, long a0, const Thing& a1) { if (self != &g_game) Unexpected(); Begin("AddPersonToConversation", 0); LogLong(a0); Log(", "); LogThing(&a1); End(); }
static void __fastcall G366(void* self, int, long a0, const Str& a1, int a2, const Thing& a3, const Thing& a4) { if (self != &g_game) Unexpected(); Begin("AddLineToConversation", 0); LogLong(a0); Log(", "); LogText(Text(a1)); Log(", "); LogBool(a2); Log(", "); LogThing(&a3); Log(", "); LogThing(&a4); End(); }
static void __fastcall G370(void* self, int, const Str& a0, void* a1) { if (self != &g_game) Unexpected(); Begin("StartMovieSequence", 0); LogText(Text(a0)); Log(", "); LogPlace(a1); End(); Bind(a1, &g_movie); }
static void __fastcall G379(void* self, int, int a0) { if (self != &g_game) Unexpected(); Begin("PauseAllNonScriptedEntities", 0); LogBool(a0); End(); }
static void __fastcall G447(void* self, int, const Thing& a0, int a1) { if (self != &g_game) Unexpected(); Begin("SetThingAsUsable", 0); LogThing(&a0); Log(", "); LogBool(a1); End(); }
static void __fastcall G469(void* self, int, const Thing& a0, int a1) { if (self != &g_game) Unexpected(); Begin("EntitySetTargetable", 0); LogThing(&a0); Log(", "); LogBool(a1); End(); }
static void __fastcall G472(void* self, int, const Thing& a0, const Thing& a1, int a2) { if (self != &g_game) Unexpected(); Begin("EntityTeleportToThing", 0); LogThing(&a0); Log(", "); LogThing(&a1); Log(", "); LogBool(a2); End(); }
static void __fastcall G473(void* self, int, const Thing& a0, const Vec& a1, float a2, int a3, int a4) { if (self != &g_game) Unexpected(); Begin("EntityTeleportToPosition", 0); LogThing(&a0); Log(", "); LogVec(a1); Log(", "); LogFloat(a2); Log(", "); LogBool(a3); Log(", "); LogBool(a4); End(); }
static void __fastcall G515(void* self, int, const Thing& a0, int a1) { if (self != &g_game) Unexpected(); Begin("EntitySetAsRespondToHit", 0); LogThing(&a0); Log(", "); LogBool(a1); End(); }
static void __fastcall G517(void* self, int, const Thing& a0, int a1, int a2) { if (self != &g_game) Unexpected(); Begin("EntitySetAsKillable", 0); LogThing(&a0); Log(", "); LogBool(a1); Log(", "); LogBool(a2); End(); }
static void __fastcall G526(void* self, int, const Thing& a0, int a1) { if (self != &g_game) Unexpected(); Begin("EntitySetAsToAddToComboMultiplierWhenHit", 0); LogThing(&a0); Log(", "); LogBool(a1); End(); }
static void __fastcall G599(void* self, int, const Thing& a0, const Thing& a1) { if (self != &g_game) Unexpected(); Begin("EntitySetThingAsAllyOfThing", 0); LogThing(&a0); Log(", "); LogThing(&a1); End(); }
static bool __fastcall G752(void* self, int, const Thing& a0, const Thing& a1, void* a2, void* a3) { if (self != &g_game) Unexpected(); Begin("GetSleepingPositionAndOrientationFromBed", 0); LogThing(&a0); Log(", "); LogThing(&a1); Log(", "); LogPlace(a2); Log(", "); LogPlace(a3); End(); ((Vec*)a2)->X = 7; ((Vec*)a2)->Y = 8; ((Vec*)a2)->Z = 9; ((Vec*)a3)->X = 7; ((Vec*)a3)->Y = 8; ((Vec*)a3)->Z = 9; return Answer("GetSleepingPositionAndOrientationFromBed", 0) != 0; }
static void __fastcall G753(void* self, int, const Thing& a0, int a1) { if (self != &g_game) Unexpected(); Begin("SetBedAvailability", 0); LogThing(&a0); Log(", "); LogBool(a1); End(); }
static float __fastcall T10(void* self, int) { Begin("GetAngleXY", self); End(); return (float)Answer("GetAngleXY", 0); }
static bool __fastcall T21(void* self, int, const Str& a0) { Begin("MsgIsHitBy", self); LogText(Text(a0)); End(); return Answer("MsgIsHitBy", 0) != 0; }
static bool __fastcall T27(void* self, int, const Str& a0) { Begin("MsgIsTalkedToBy", self); LogText(Text(a0)); End(); return Answer("MsgIsTalkedToBy", 0) != 0; }
static bool __fastcall T41(void* self, int, long a0, const Str& a1) { Begin("MsgIsHitBySpecialAbilityFrom", self); LogLong(a0); Log(", "); LogText(Text(a1)); End(); return Answer("MsgIsHitBySpecialAbilityFrom", 0) != 0; }
static bool __fastcall T42(void* self, int, const Str& a0) { Begin("MsgIsHitByAnySpecialAbilityFrom", self); LogText(Text(a0)); End(); return Answer("MsgIsHitByAnySpecialAbilityFrom", 0) != 0; }
static void* __fastcall H12(void* self, int, void* result) { Begin("GetScriptThing", self); End(); Make((Thing*)result, "GetScriptThing"); return result; }
static void __fastcall H13(void* self, int, const Thing& a0, const char* a1, long a2, int a3, int a4, int a5) { Begin("Speak", self); LogThing(&a0); Log(", "); LogText(a1); Log(", "); LogLong(a2); Log(", "); LogBool(a3); Log(", "); LogBool(a4); Log(", "); LogBool(a5); End(); }
static void __fastcall H14(void* self, int, const Thing& a0, long a1, long a2, int a3, int a4, int a5) { Begin("Speak", self); LogThing(&a0); Log(", "); LogLong(a1); Log(", "); LogLong(a2); Log(", "); LogBool(a3); Log(", "); LogBool(a4); Log(", "); LogBool(a5); End(); }
static void __fastcall H20(void* self, int, const Str& a0, long a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8) { Begin("PlayLoopingAnimation", self); LogText(Text(a0)); Log(", "); LogLong(a1); Log(", "); LogBool(a2); Log(", "); LogBool(a3); Log(", "); LogBool(a4); Log(", "); LogBool(a5); Log(", "); LogBool(a6); Log(", "); LogBool(a7); Log(", "); LogBool(a8); End(); }
static void __fastcall H22(void* self, int) { Begin("ClearAllActionsIncludingLoopingAnimations", self); End(); }
static bool __fastcall H26(void* self, int) { Begin("IsPerformingScriptTask", self); End(); return Answer("IsPerformingScriptTask", 0) != 0; }
extern "C" void __fastcall E1(void* self, int) { Begin("ClearAllActionsIncludingLoopingAnimations", self); End(); }
extern "C" bool __fastcall E2(const Thing& a0, const Thing& a1, float a2) { Begin("IsDistanceBetweenThingsUnder", 0); LogThing(&a0); Log(", "); LogThing(&a1); Log(", "); LogFloat(a2); End(); return Answer("IsDistanceBetweenThingsUnder", 0) != 0; }
extern "C" bool __fastcall E3(void* self, int) { Begin("IsPerformingScriptTask", self); End(); return Answer("IsPerformingScriptTask", 0) != 0; }
extern "C" void __fastcall E4(void* self, int, const Str& a0, long a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8) { Begin("PlayLoopingAnimation", self); LogText(Text(a0)); Log(", "); LogLong(a1); Log(", "); LogBool(a2); Log(", "); LogBool(a3); Log(", "); LogBool(a4); Log(", "); LogBool(a5); Log(", "); LogBool(a6); Log(", "); LogBool(a7); Log(", "); LogBool(a8); End(); }
extern "C" void __fastcall E5(void* self, int, const Thing& a0, const char* a1, long a2, int a3, int a4, int a5) { Begin("Speak", self); LogThing(&a0); Log(", "); LogText(a1); Log(", "); LogLong(a2); Log(", "); LogBool(a3); Log(", "); LogBool(a4); Log(", "); LogBool(a5); End(); }
extern "C" void __fastcall Row(void*, int);
// one run: the thread ends at the question number stopAt
static void Run(const Rule* rules, int count, int stopAt)
{
    int i;
    for (i = 0; i < 918; ++i) g_gameTable[i] = (void*)&Unexpected; for (i = 0; i < 79; ++i) g_thingTable[i] = (void*)&Unexpected; for (i = 0; i < 30; ++i) g_handleTable[i] = (void*)&Unexpected;
    g_thingTable[0] = (void*)&ThingDelete;
    g_gameTable[7] = (void*)&G7;
    g_gameTable[8] = (void*)&G8;
    g_gameTable[10] = (void*)&G10;
    g_gameTable[70] = (void*)&G70;
    g_gameTable[72] = (void*)&G72;
    g_gameTable[87] = (void*)&G87;
    g_gameTable[88] = (void*)&G88;
    g_gameTable[89] = (void*)&G89;
    g_gameTable[90] = (void*)&G90;
    g_gameTable[264] = (void*)&G264;
    g_gameTable[358] = (void*)&G358;
    g_gameTable[364] = (void*)&G364;
    g_gameTable[365] = (void*)&G365;
    g_gameTable[366] = (void*)&G366;
    g_gameTable[370] = (void*)&G370;
    g_gameTable[379] = (void*)&G379;
    g_gameTable[447] = (void*)&G447;
    g_gameTable[469] = (void*)&G469;
    g_gameTable[472] = (void*)&G472;
    g_gameTable[473] = (void*)&G473;
    g_gameTable[515] = (void*)&G515;
    g_gameTable[517] = (void*)&G517;
    g_gameTable[526] = (void*)&G526;
    g_gameTable[599] = (void*)&G599;
    g_gameTable[752] = (void*)&G752;
    g_gameTable[753] = (void*)&G753;
    g_thingTable[10] = (void*)&T10;
    g_thingTable[21] = (void*)&T21;
    g_thingTable[27] = (void*)&T27;
    g_thingTable[41] = (void*)&T41;
    g_thingTable[42] = (void*)&T42;
    g_handleTable[12] = (void*)&H12;
    g_handleTable[13] = (void*)&H13;
    g_handleTable[14] = (void*)&H14;
    g_handleTable[20] = (void*)&H20;
    g_handleTable[22] = (void*)&H22;
    g_handleTable[26] = (void*)&H26;
    memset(g_pool, 0, sizeof g_pool); memset(g_handlePool, 0, sizeof g_handlePool); memset(g_heap, 0, sizeof g_heap); g_heapEnd = g_heapLive = g_castSize = 0; g_log[0] = 0; g_logEnd = g_impls = g_strings = g_frames = g_checks = g_placed = g_askedCount = 0; g_rules = rules; g_ruleCount = count; g_stopAt = stopAt;
    g_things.Count = g_handle.Count = g_movie.Count = 1; g_things.Delete = g_handle.Delete = g_movie.Delete = &Die; memset(g_self.Raw, 0, sizeof g_self.Raw); memset(g_parent, 0, sizeof g_parent); memset(g_master, 0, sizeof g_master); for (i = 0; i < (int)sizeof g_defData / 4; ++i) ((float*)g_defData)[i] = (float)(i * 4);   // a number of the definition is its own offset
    *(void**)(g_self.Raw + 4) = &g_game; Make((Thing*)(g_self.Raw + 8), "Me"); *(void**)(g_self.Raw + 0x14) = g_parent; *(void**)(g_self.Raw + 0x18) = g_master; *(void**)(g_parent + 0x40) = &g_game; *(void**)(g_parent + 0x44) = g_master;
    memcpy(g_before, g_parent, sizeof g_parent); memcpy(g_before + sizeof g_parent, g_self.Raw, sizeof g_self.Raw); memcpy(g_before + sizeof g_parent + sizeof g_self.Raw, g_master, sizeof g_master); Later();
    Row(g_self.Raw, 0);
    for (i = 0; i < (int)sizeof g_before; ++i) {                                                    // what the script changed in the parent, in itself and in the master data
        int in = i < (int)sizeof g_parent ? 0 : i < (int)(sizeof g_parent + sizeof g_self.Raw) ? 1 : 2; int at = i - (in ? sizeof g_parent : 0) - (in == 2 ? sizeof g_self.Raw : 0); unsigned char now = (in == 0 ? g_parent : in == 1 ? g_self.Raw : g_master)[at];
        if (!(i & 3)) {
            void* p = *(void**)((in == 0 ? g_parent : in == 1 ? g_self.Raw : g_master) + at); char b[40];
            if (p != *(void**)(g_before + i) && (p == &g_things || p == &g_handle || p == &g_movie)) { sprintf(b, "%c+%x=%s ", "PSM"[in], at, p == &g_things ? "thing" : p == &g_handle ? "handle" : "movie"); Log(b); }
            if (p >= (void*)g_pool && p <= (void*)(g_pool + 16)) { if (p != *(void**)(g_before + i)) { sprintf(b, "%c+%x=place %d ", "PSM"[in], at, (int)((Thing*)p - g_pool)); Log(b); } i += 3; continue; }
            if (p == &g_things || p == &g_handle || p == &g_movie || p == &g_bound || p == g_thingTable || p == g_handleTable || (p >= (void*)g_impl && p < (void*)(g_impl + 40))) { i += 3; continue; }
        }
        if (now != g_before[i]) { char b[40]; sprintf(b, "%c+%x=%d ", "PSM"[in], at, now); Log(b); }
    }
    if (g_pool[0].Table) { Log("vector: "); for (i = 0; i < 16 && g_pool[i].Table; ++i) { LogThing(&g_pool[i]); Log(" "); } }
    for (i = 0; i < 4; ++i) if (g_handlePool[i].Info) { Log("handle in place "); LogLong(i); Log(" "); }
    // nothing is left behind: the only references are the test's own and those that stand in the script and its parent, and every text has ended
    if (g_things.Count != 1 + Held(&g_things) || g_handle.Count != 1 + Held(&g_handle) || g_movie.Count != 1 + Held(&g_movie) || g_strings || g_heapLive || (g_stopAt && g_checks > g_stopAt)) { char b[120]; sprintf(b, "LEFT things %ld handles %ld movies %ld texts %d blocks %d questions %d ", g_things.Count, g_handle.Count, g_movie.Count, g_strings, g_heapLive, g_checks); Log(b); }
}
struct Tail { int From, To; const char* Log; };                                                 // what follows when the thread ends at the questions From to To
// the whole log; then for every earlier end of the thread: the same log up to that question and only its tail behind it
static int Go(const char* what, const Rule* rules, int count, int stopAt, const char* want, const Tail* tails)
{
    static char full[sizeof g_log]; int k, i, t = 0;
    Run(rules, count, stopAt);
    if (strcmp(g_log, want)) { for (i = 0; g_log[i] && g_log[i] == want[i]; ++i) { } printf("00ec5de0_TEST FAIL %s at %d\n  ran      %.300s\n  expected %.300s\n", what, i, g_log + (i > 60 ? i - 60 : 0), want + (i > 60 ? i - 60 : 0)); return 1; }
    strcpy(full, g_log);
    for (k = 1; k < stopAt; ++k) {
        int seen = 0; for (i = 0; full[i] && seen < k; ++i) if (full[i] == '?') ++seen;
        if (seen < k) break;
        while (tails[t].To < k) ++t;
        Run(rules, count, k); if (full[i] == ' ') ++i;
        if (strncmp(g_log, full, i) || g_checks != k || strcmp(g_log + i, tails[t].Log)) { printf("00ec5de0_TEST FAIL %s, thread ends at question %d: %.300s, expected %.300s\n", what, k, g_log + i, tails[t].Log); return 1; }
    }
    return 0;
}
int main()
{
    static const Rule Rules1[] = { { "P+68", 0, 0, 1 }, { "MsgIsHitByAnySpecialAbilityFrom", 1, 1, 1 } };
    static const Tail Tails1[] = { { 1, 2, "" }, { 3, 5, "DeregisterTimer(0) " }, { 6, 6, "PauseAllNonScriptedEntities(false) DeregisterTimer(0) " }, { 7, 39, "DeregisterTimer(0) " }, { 999, 999, "" } };
    if (Go("scenario 1", Rules1, 2, 40,
        "Predicate(alive Me) F ? &0.IsValid() StartScriptingEntity(Me, &0, 4) ? RegisterTimer() GetThingWithScriptName('SickChildBed') "
        "GetSleepingPositionAndOrientationFromBed(Me, SickChildBed, &1, &2) EntityTeleportToPosition(Me, 7/8/9, 0.114405341, false, false) "
        "&0.PlayLoopingAnimation('D+748', -1, false, false, false, true, false, false, false) GetThingWithScriptName('SickChildBed') "
        "SetBedAvailability(SickChildBed, false) GetThingWithScriptName('SickChildBed') SetThingAsUsable(SickChildBed, false) EntitySetTargetable(Me, false) "
        "EntitySetAsRespondToHit(Me, false) EntitySetAsKillable(Me, false, false) EntitySetAsToAddToComboMultiplierWhenHit(Me, false) ? "
        "GetThingWithScriptName('SickChildBed') SetBedAvailability(SickChildBed, true) GetThingWithScriptName('MK_SC_BOY') EntityTeleportToThing(Me, "
        "MK_SC_BOY, false) &0.ClearAllActionsIncludingLoopingAnimations() EntitySetAsRespondToHit(Me, true) EntitySetTargetable(Me, true) ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitBySpecialAbilityFrom(14, 'SCRIPT_NAME_HERO') ? StartMovieSequence('', &3) PauseAllNonScriptedEntities(true) &0.GetScriptThing() "
        "GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_MOTHER_HIT', 0, false, true, false) &0.IsPerformingScriptTask() ? GetHero() "
        "EntitySetThingAsAllyOfThing(Me, Hero) GetHero() EntitySetThingAsAllyOfThing(Hero, Me) PauseAllNonScriptedEntities(false) F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "DeregisterTimer(0) ", Tails1)) return 1;
    static const Rule Rules2[] = { { "RegisterTimer", 1, 1, 20 }, { "IsDistanceBetweenThingsUnder", 1, 99, 1 } };
    static const Tail Tails2[] = { { 1, 2, "" }, { 3, 23, "DeregisterTimer(20) " }, { 999, 999, "" } };
    if (Go("scenario 2", Rules2, 2, 24,
        "Predicate(alive Me) F ? &0.IsValid() StartScriptingEntity(Me, &0, 4) ? RegisterTimer() GetThingWithScriptName('SickChildBed') "
        "GetSleepingPositionAndOrientationFromBed(Me, SickChildBed, &1, &2) EntityTeleportToPosition(Me, 7/8/9, 0.114405341, false, false) "
        "&0.PlayLoopingAnimation('D+748', -1, false, false, false, true, false, false, false) GetThingWithScriptName('SickChildBed') "
        "SetBedAvailability(SickChildBed, false) GetThingWithScriptName('SickChildBed') SetThingAsUsable(SickChildBed, false) EntitySetTargetable(Me, false) "
        "EntitySetAsRespondToHit(Me, false) EntitySetAsKillable(Me, false, false) EntitySetAsToAddToComboMultiplierWhenHit(Me, false) F ? GetTimer(20) "
        "GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 14) ? AddNewConversation(Me, false, false) GetHero() AddPersonToConversation(0, Hero) "
        "TextEntryExists('TEXT_QST_B10_BOY_JABBERS_10') GetHero() AddLineToConversation(0, 'TEXT_QST_B10_BOY_JABBERS_10', false, Me, Hero) SetTimer(20, 20) F "
        "? GetTimer(20) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 14) ? AddNewConversation(Me, false, false) GetHero() AddPersonToConversation(0, Hero) "
        "TextEntryExists('TEXT_QST_B10_BOY_JABBERS_20') GetHero() AddLineToConversation(0, 'TEXT_QST_B10_BOY_JABBERS_10', false, Me, Hero) SetTimer(20, 20) F "
        "? GetTimer(20) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 14) ? AddNewConversation(Me, false, false) GetHero() AddPersonToConversation(0, Hero) "
        "TextEntryExists('TEXT_QST_B10_BOY_JABBERS_20') GetHero() AddLineToConversation(0, 'TEXT_QST_B10_BOY_JABBERS_10', false, Me, Hero) SetTimer(20, 20) F "
        "? GetTimer(20) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 14) ? AddNewConversation(Me, false, false) GetHero() AddPersonToConversation(0, Hero) "
        "TextEntryExists('TEXT_QST_B10_BOY_JABBERS_20') GetHero() AddLineToConversation(0, 'TEXT_QST_B10_BOY_JABBERS_10', false, Me, Hero) SetTimer(20, 20) F "
        "? GetTimer(20) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 14) ? AddNewConversation(Me, false, false) GetHero() AddPersonToConversation(0, Hero) "
        "TextEntryExists('TEXT_QST_B10_BOY_JABBERS_20') GetHero() AddLineToConversation(0, 'TEXT_QST_B10_BOY_JABBERS_10', false, Me, Hero) SetTimer(20, 20) F "
        "? GetTimer(20) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 14) ? AddNewConversation(Me, false, false) GetHero() AddPersonToConversation(0, Hero) "
        "TextEntryExists('TEXT_QST_B10_BOY_JABBERS_20') GetHero() AddLineToConversation(0, 'TEXT_QST_B10_BOY_JABBERS_10', false, Me, Hero) SetTimer(20, 20) F "
        "? GetTimer(20) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 14) ? AddNewConversation(Me, false, false) GetHero() AddPersonToConversation(0, Hero) "
        "TextEntryExists('TEXT_QST_B10_BOY_JABBERS_20') GetHero() AddLineToConversation(0, 'TEXT_QST_B10_BOY_JABBERS_10', false, Me, Hero) SetTimer(20, 20) F "
        "? GetTimer(20) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 14) ? AddNewConversation(Me, false, false) GetHero() AddPersonToConversation(0, Hero) "
        "TextEntryExists('TEXT_QST_B10_BOY_JABBERS_20') GetHero() AddLineToConversation(0, 'TEXT_QST_B10_BOY_JABBERS_10', false, Me, Hero) SetTimer(20, 20) F "
        "? GetTimer(20) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 14) ? AddNewConversation(Me, false, false) GetHero() AddPersonToConversation(0, Hero) "
        "TextEntryExists('TEXT_QST_B10_BOY_JABBERS_20') GetHero() AddLineToConversation(0, 'TEXT_QST_B10_BOY_JABBERS_10', false, Me, Hero) SetTimer(20, 20) F "
        "? GetTimer(20) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 14) ? AddNewConversation(Me, false, false) GetHero() AddPersonToConversation(0, Hero) "
        "TextEntryExists('TEXT_QST_B10_BOY_JABBERS_20') GetHero() AddLineToConversation(0, 'TEXT_QST_B10_BOY_JABBERS_10', false, Me, Hero) SetTimer(20, 20) F "
        "? GetTimer(20) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 14) ? DeregisterTimer(20) ", Tails2)) return 1;
    static const Rule Rules3[] = { { "RegisterTimer", 1, 1, 9 }, { "MsgIsTalkedToBy", 1, 99, 1 }, { "P+68", 4, 0, 1 } };
    static const Tail Tails3[] = { { 1, 2, "" }, { 3, 11, "DeregisterTimer(9) " }, { 12, 12, "PauseAllNonScriptedEntities(false) DeregisterTimer(9) " }, { 13, 14, "DeregisterTimer(9) " }, { 15, 15, "PauseAllNonScriptedEntities(false) DeregisterTimer(9) " }, { 16, 17, "DeregisterTimer(9) " }, { 18, 18, "PauseAllNonScriptedEntities(false) DeregisterTimer(9) " }, { 19, 20, "DeregisterTimer(9) " }, { 21, 21, "PauseAllNonScriptedEntities(false) DeregisterTimer(9) " }, { 22, 23, "DeregisterTimer(9) " }, { 999, 999, "" } };
    if (Go("scenario 3", Rules3, 3, 24,
        "Predicate(alive Me) F ? &0.IsValid() StartScriptingEntity(Me, &0, 4) ? RegisterTimer() GetThingWithScriptName('SickChildBed') "
        "GetSleepingPositionAndOrientationFromBed(Me, SickChildBed, &1, &2) EntityTeleportToPosition(Me, 7/8/9, 0.114405341, false, false) "
        "&0.PlayLoopingAnimation('D+748', -1, false, false, false, true, false, false, false) GetThingWithScriptName('SickChildBed') "
        "SetBedAvailability(SickChildBed, false) GetThingWithScriptName('SickChildBed') SetThingAsUsable(SickChildBed, false) EntitySetTargetable(Me, false) "
        "EntitySetAsRespondToHit(Me, false) EntitySetAsKillable(Me, false, false) EntitySetAsToAddToComboMultiplierWhenHit(Me, false) F ? GetTimer(9) "
        "GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 14) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) TextEntryExists('TEXT_QST_B10_BOY_JABBERS_10') GetHero() AddLineToConversation(0, 'TEXT_QST_B10_BOY_JABBERS_10', "
        "false, Me, Hero) SetTimer(9, 20) F ? GetTimer(9) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 14) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? "
        "AddNewConversation(Me, false, false) GetHero() AddPersonToConversation(0, Hero) TextEntryExists('TEXT_QST_B10_BOY_JABBERS_20') GetHero() "
        "AddLineToConversation(0, 'TEXT_QST_B10_BOY_JABBERS_10', false, Me, Hero) SetTimer(9, 20) F ? GetTimer(9) GetHero() IsDistanceBetweenThingsUnder(Me, "
        "Hero, 14) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? AddNewConversation(Me, false, false) GetHero() AddPersonToConversation(0, Hero) "
        "TextEntryExists('TEXT_QST_B10_BOY_JABBERS_20') GetHero() AddLineToConversation(0, 'TEXT_QST_B10_BOY_JABBERS_10', false, Me, Hero) SetTimer(9, 20) ? "
        "GetThingWithScriptName('SickChildBed') SetBedAvailability(SickChildBed, true) GetThingWithScriptName('MK_SC_BOY') EntityTeleportToThing(Me, "
        "MK_SC_BOY, false) &0.ClearAllActionsIncludingLoopingAnimations() EntitySetAsRespondToHit(Me, true) EntitySetTargetable(Me, true) ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? StartMovieSequence('', &3) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) "
        "GetHero() &0.Speak(Hero, 'TEXT_QST_B10_BOY_CURED_10', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? "
        "StartMovieSequence('', &3) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_BOY_CURED_10', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? "
        "StartMovieSequence('', &3) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_BOY_CURED_10', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? "
        "StartMovieSequence('', &3) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_BOY_CURED_10', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? "
        "StartMovieSequence('', &3) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_BOY_CURED_10', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) DeregisterTimer(9) ", Tails3)) return 1;
    static const Rule Rules4[] = { { "StartScriptingEntity", 1, 99, 0 } };
    static const Tail Tails4[] = { { 1, 23, "" }, { 999, 999, "" } };
    if (Go("scenario 4", Rules4, 1, 24,
        "Predicate(alive Me) F ? &0.IsValid() StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? "
        "StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? "
        "StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? "
        "StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? "
        "StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? "
        "StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? ", Tails4)) return 1;
    static const Rule Rules5[] = { { "RegisterTimer", 1, 1, -1 }, { "MsgIsTalkedToBy", 1, 99, 1 }, { "GetHealth", 1, 1, 8 }, { "TextEntryExists", 1, 100, 1 }, { "GetAngleXY", 2, 101, 2 }, { "TextEntryExists", 4, 5, 0 }, { "P+68", 9, 0, 0 }, { "AddNewConversation", 2, 2, -1 }, { "StartScriptingEntity", 8, 8, 0 }, { "AddNewConversation", 5, 7, -1 }, { "GetAngleXY", 1, 1, -1 }, { "P+68", 3, 0, 2 }, { "IsPerformingScriptTask", 1, 100, 1 } };
    static const Tail Tails5[] = { { 1, 2, "" }, { 3, 9, "DeregisterTimer(-1) " }, { 10, 54, "PauseAllNonScriptedEntities(false) DeregisterTimer(-1) " }, { 999, 999, "" } };
    if (Go("scenario 5", Rules5, 13, 55,
        "Predicate(alive Me) F ? &0.IsValid() StartScriptingEntity(Me, &0, 4) ? RegisterTimer() GetThingWithScriptName('SickChildBed') "
        "GetSleepingPositionAndOrientationFromBed(Me, SickChildBed, &1, &2) EntityTeleportToPosition(Me, 7/8/9, 0.114405341, false, false) "
        "&0.PlayLoopingAnimation('D+748', -1, false, false, false, true, false, false, false) GetThingWithScriptName('SickChildBed') "
        "SetBedAvailability(SickChildBed, false) GetThingWithScriptName('SickChildBed') SetThingAsUsable(SickChildBed, false) EntitySetTargetable(Me, false) "
        "EntitySetAsRespondToHit(Me, false) EntitySetAsKillable(Me, false, false) EntitySetAsToAddToComboMultiplierWhenHit(Me, false) F ? GetTimer(-1) "
        "GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 14) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) TextEntryExists('TEXT_QST_B10_BOY_JABBERS_10') GetHero() AddLineToConversation(0, 'TEXT_QST_B10_BOY_JABBERS_10', "
        "false, Me, Hero) SetTimer(-1, 20) F ? GetTimer(-1) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 14) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? "
        "AddNewConversation(Me, false, false) GetHero() AddPersonToConversation(-1, Hero) TextEntryExists('TEXT_QST_B10_BOY_JABBERS_20') GetHero() "
        "AddLineToConversation(-1, 'TEXT_QST_B10_BOY_JABBERS_20', false, Me, Hero) SetTimer(-1, 20) ? GetThingWithScriptName('SickChildBed') "
        "SetBedAvailability(SickChildBed, true) GetThingWithScriptName('MK_SC_BOY') EntityTeleportToThing(Me, MK_SC_BOY, false) "
        "&0.ClearAllActionsIncludingLoopingAnimations() EntitySetAsRespondToHit(Me, true) EntitySetTargetable(Me, true) ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? StartMovieSequence('', &3) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) "
        "GetHero() &0.Speak(Hero, 'TEXT_QST_B10_BOY_CURED_10', 0, false, true, false) &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "PauseAllNonScriptedEntities(false) DeregisterTimer(-1) ", Tails5)) return 1;
    static const Rule Rules6[] = { { "IsPerformingScriptTask", 1, 100, 1 }, { "P+68", 1, 0, 1 }, { "P+68", 3, 0, 2 }, { "TextEntryExists", 2, 4, 1 }, { "MsgIsHitByAnySpecialAbilityFrom", 1, 2, 1 }, { "GetSleepingPositionAndOrientationFromBed", 2, 4, 1 }, { "RegisterTimer", 1, 3, 4 }, { "IsDistanceBetweenThingsUnder", 8, 8, 0 } };
    static const Tail Tails6[] = { { 1, 2, "" }, { 3, 5, "DeregisterTimer(4) " }, { 6, 29, "PauseAllNonScriptedEntities(false) DeregisterTimer(4) " }, { 999, 999, "" } };
    if (Go("scenario 6", Rules6, 8, 30,
        "Predicate(alive Me) F ? &0.IsValid() StartScriptingEntity(Me, &0, 4) ? RegisterTimer() GetThingWithScriptName('SickChildBed') "
        "GetSleepingPositionAndOrientationFromBed(Me, SickChildBed, &1, &2) EntityTeleportToPosition(Me, 7/8/9, 0.114405341, false, false) "
        "&0.PlayLoopingAnimation('D+748', -1, false, false, false, true, false, false, false) GetThingWithScriptName('SickChildBed') "
        "SetBedAvailability(SickChildBed, false) GetThingWithScriptName('SickChildBed') SetThingAsUsable(SickChildBed, false) EntitySetTargetable(Me, false) "
        "EntitySetAsRespondToHit(Me, false) EntitySetAsKillable(Me, false, false) EntitySetAsToAddToComboMultiplierWhenHit(Me, false) ? "
        "GetThingWithScriptName('SickChildBed') SetBedAvailability(SickChildBed, true) GetThingWithScriptName('MK_SC_BOY') EntityTeleportToThing(Me, "
        "MK_SC_BOY, false) &0.ClearAllActionsIncludingLoopingAnimations() EntitySetAsRespondToHit(Me, true) EntitySetTargetable(Me, true) ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitBySpecialAbilityFrom(14, 'SCRIPT_NAME_HERO') ? StartMovieSequence('', &3) PauseAllNonScriptedEntities(true) &0.GetScriptThing() "
        "GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_MOTHER_HIT', 0, false, true, false) &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "PauseAllNonScriptedEntities(false) DeregisterTimer(4) ", Tails6)) return 1;
    static const Rule Rules7[] = { { "GetTimer", 1, 99, 1 } };
    static const Tail Tails7[] = { { 1, 2, "" }, { 3, 23, "DeregisterTimer(0) " }, { 999, 999, "" } };
    if (Go("scenario 7", Rules7, 1, 24,
        "Predicate(alive Me) F ? &0.IsValid() StartScriptingEntity(Me, &0, 4) ? RegisterTimer() GetThingWithScriptName('SickChildBed') "
        "GetSleepingPositionAndOrientationFromBed(Me, SickChildBed, &1, &2) EntityTeleportToPosition(Me, 7/8/9, 0.114405341, false, false) "
        "&0.PlayLoopingAnimation('D+748', -1, false, false, false, true, false, false, false) GetThingWithScriptName('SickChildBed') "
        "SetBedAvailability(SickChildBed, false) GetThingWithScriptName('SickChildBed') SetThingAsUsable(SickChildBed, false) EntitySetTargetable(Me, false) "
        "EntitySetAsRespondToHit(Me, false) EntitySetAsKillable(Me, false, false) EntitySetAsToAddToComboMultiplierWhenHit(Me, false) F ? GetTimer(0) "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "F ? GetTimer(0) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "F ? GetTimer(0) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "F ? GetTimer(0) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "F ? GetTimer(0) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? DeregisterTimer(0) ", Tails7)) return 1;
    static const Rule Rules8[] = { { "AddNewConversation", 4, 5, -1 }, { "RegisterTimer", 1, 1, 6 }, { "P+68", 5, 0, 4 }, { "MsgIsHitBy", 4, 103, 1 } };
    static const Tail Tails8[] = { { 1, 2, "" }, { 3, 12, "DeregisterTimer(6) " }, { 13, 13, "PauseAllNonScriptedEntities(false) DeregisterTimer(6) " }, { 14, 15, "DeregisterTimer(6) " }, { 16, 16, "PauseAllNonScriptedEntities(false) DeregisterTimer(6) " }, { 17, 18, "DeregisterTimer(6) " }, { 19, 19, "PauseAllNonScriptedEntities(false) DeregisterTimer(6) " }, { 20, 21, "DeregisterTimer(6) " }, { 22, 22, "PauseAllNonScriptedEntities(false) DeregisterTimer(6) " }, { 23, 24, "DeregisterTimer(6) " }, { 25, 25, "PauseAllNonScriptedEntities(false) DeregisterTimer(6) " }, { 26, 27, "DeregisterTimer(6) " }, { 28, 28, "PauseAllNonScriptedEntities(false) DeregisterTimer(6) " }, { 29, 30, "DeregisterTimer(6) " }, { 31, 31, "PauseAllNonScriptedEntities(false) DeregisterTimer(6) " }, { 32, 33, "DeregisterTimer(6) " }, { 34, 34, "PauseAllNonScriptedEntities(false) DeregisterTimer(6) " }, { 35, 36, "DeregisterTimer(6) " }, { 37, 37, "PauseAllNonScriptedEntities(false) DeregisterTimer(6) " }, { 38, 39, "DeregisterTimer(6) " }, { 999, 999, "" } };
    if (Go("scenario 8", Rules8, 4, 40,
        "Predicate(alive Me) F ? &0.IsValid() StartScriptingEntity(Me, &0, 4) ? RegisterTimer() GetThingWithScriptName('SickChildBed') "
        "GetSleepingPositionAndOrientationFromBed(Me, SickChildBed, &1, &2) EntityTeleportToPosition(Me, 7/8/9, 0.114405341, false, false) "
        "&0.PlayLoopingAnimation('D+748', -1, false, false, false, true, false, false, false) GetThingWithScriptName('SickChildBed') "
        "SetBedAvailability(SickChildBed, false) GetThingWithScriptName('SickChildBed') SetThingAsUsable(SickChildBed, false) EntitySetTargetable(Me, false) "
        "EntitySetAsRespondToHit(Me, false) EntitySetAsKillable(Me, false, false) EntitySetAsToAddToComboMultiplierWhenHit(Me, false) F ? GetTimer(6) "
        "GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 14) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(6) GetHero() "
        "IsDistanceBetweenThingsUnder(Me, Hero, 14) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(6) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, "
        "14) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(6) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 14) "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? GetThingWithScriptName('SickChildBed') SetBedAvailability(SickChildBed, true) "
        "GetThingWithScriptName('MK_SC_BOY') EntityTeleportToThing(Me, MK_SC_BOY, false) &0.ClearAllActionsIncludingLoopingAnimations() "
        "EntitySetAsRespondToHit(Me, true) EntitySetTargetable(Me, true) ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? "
        "StartMovieSequence('', &3) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_MOTHER_HIT', 0, false, true, false) &0.IsPerformingScriptTask() ? GetHero() EntitySetThingAsAllyOfThing(Me, Hero) GetHero() "
        "EntitySetThingAsAllyOfThing(Hero, Me) PauseAllNonScriptedEntities(false) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "? StartMovieSequence('', &3) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_MOTHER_HIT', 0, false, true, false) &0.IsPerformingScriptTask() ? GetHero() EntitySetThingAsAllyOfThing(Me, Hero) GetHero() "
        "EntitySetThingAsAllyOfThing(Hero, Me) PauseAllNonScriptedEntities(false) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "? StartMovieSequence('', &3) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_MOTHER_HIT', 0, false, true, false) &0.IsPerformingScriptTask() ? GetHero() EntitySetThingAsAllyOfThing(Me, Hero) GetHero() "
        "EntitySetThingAsAllyOfThing(Hero, Me) PauseAllNonScriptedEntities(false) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "? StartMovieSequence('', &3) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_MOTHER_HIT', 0, false, true, false) &0.IsPerformingScriptTask() ? GetHero() EntitySetThingAsAllyOfThing(Me, Hero) GetHero() "
        "EntitySetThingAsAllyOfThing(Hero, Me) PauseAllNonScriptedEntities(false) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "? StartMovieSequence('', &3) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_MOTHER_HIT', 0, false, true, false) &0.IsPerformingScriptTask() ? GetHero() EntitySetThingAsAllyOfThing(Me, Hero) GetHero() "
        "EntitySetThingAsAllyOfThing(Hero, Me) PauseAllNonScriptedEntities(false) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "? StartMovieSequence('', &3) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_MOTHER_HIT', 0, false, true, false) &0.IsPerformingScriptTask() ? GetHero() EntitySetThingAsAllyOfThing(Me, Hero) GetHero() "
        "EntitySetThingAsAllyOfThing(Hero, Me) PauseAllNonScriptedEntities(false) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "? StartMovieSequence('', &3) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_MOTHER_HIT', 0, false, true, false) &0.IsPerformingScriptTask() ? GetHero() EntitySetThingAsAllyOfThing(Me, Hero) GetHero() "
        "EntitySetThingAsAllyOfThing(Hero, Me) PauseAllNonScriptedEntities(false) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "? StartMovieSequence('', &3) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_MOTHER_HIT', 0, false, true, false) &0.IsPerformingScriptTask() ? GetHero() EntitySetThingAsAllyOfThing(Me, Hero) GetHero() "
        "EntitySetThingAsAllyOfThing(Hero, Me) PauseAllNonScriptedEntities(false) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "? StartMovieSequence('', &3) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_MOTHER_HIT', 0, false, true, false) &0.IsPerformingScriptTask() ? GetHero() EntitySetThingAsAllyOfThing(Me, Hero) GetHero() "
        "EntitySetThingAsAllyOfThing(Hero, Me) PauseAllNonScriptedEntities(false) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "? StartMovieSequence('', &3) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_MOTHER_HIT', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) DeregisterTimer(6) ", Tails8)) return 1;
    printf("00ec5de0_TEST PASS\n");
    return 0;
}

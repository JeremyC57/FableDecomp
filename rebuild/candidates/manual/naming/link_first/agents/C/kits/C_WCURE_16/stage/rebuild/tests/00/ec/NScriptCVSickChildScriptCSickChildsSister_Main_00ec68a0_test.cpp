// Behaviour test of 0x00EC68A0 NScript::CV_SickChildScript::CSickChildsSister::Main(), linked with the row's own object.
// Every function outside and every virtual slot the row uses is a stand-in that writes its name and what it was given into a log and gives back the answer
// of the scenario; anything else ends the test. `F` = one frame passes (NewScriptFrame), `?` = the question whether the thread ends.
// The logs below were written down from runs of the row itself, whose bytes are those of Fable.exe: they hold the row to what retail does.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??0CBaseObject@@IAE@XZ=@Same@8")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@TextStart@16")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@TextNone@8")
#pragma comment(linker, "/alternatename:??0CScriptThing@@QAE@ABV0@@Z=@ThingCopy@12")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@Nothing@8")
#pragma comment(linker, "/alternatename:??1CBaseObject@@MAE@XZ=@Nothing@8")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@TextEnd@8")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@TextAssign@12")
#pragma comment(linker, "/alternatename:??BCCharString@@QBEPBDXZ=@TextChars@8")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@PBDABV0@@Z=@TextPlusChars@12")
#pragma comment(linker, "/alternatename:?ClearAllActions@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=@E1@8")
#pragma comment(linker, "/alternatename:?ClearCommands@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=@E2@8")
#pragma comment(linker, "/alternatename:?FollowThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@M_N@Z=@E3@20")
#pragma comment(linker, "/alternatename:?GDefaultToUsingPhysicsInCutsceneAnimations@NGlobalConsole@@3_NA=_g_physics")
#pragma comment(linker, "/alternatename:?GFIntToCharString@@YI?AVCCharString@@J@Z=@TextOfLong@8")
#pragma comment(linker, "/alternatename:?GetDistanceBetweenThings@@YIMABVCScriptThing@@0@Z=@E4@8")
#pragma comment(linker, "/alternatename:?GetScriptThing@CScriptGameResourceObjectScriptedThingBase@@UBE?AVCScriptThing@@XZ=@GetScriptThing@12")
#pragma comment(linker, "/alternatename:?GetString@CDefString@@QBE?AVCCharString@@XZ=@DefinitionText@12")
#pragma comment(linker, "/alternatename:?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ=@Terminating@8")
#pragma comment(linker, "/alternatename:?IsDistanceBetweenThingsUnder@@YI_NABVCScriptThing@@0M@Z=@E5@12")
#pragma comment(linker, "/alternatename:?IsPerformingScriptTask@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ=@E6@8")
#pragma comment(linker, "/alternatename:?IsValid@CScriptGameResourceObjectScriptedThingBase@@QBE_NXZ=@IsValid@8")
#pragma comment(linker, "/alternatename:?MoveToPosition@CScriptGameResourceObjectScriptedThingBase@@UAEXABVC3DVector@@MW4EScriptEntityMoveType@@_N2@Z=@E7@28")
#pragma comment(linker, "/alternatename:?NullCoord@CScriptThing@@1VC3DVector@@A=_g_nullCoord")
#pragma comment(linker, "/alternatename:?PlayAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@_N111111@Z=@E8@40")
#pragma comment(linker, "/alternatename:?Release@CScriptGameResourceObjectScriptedThingBase@@QAEXXZ=@HandleRelease@8")
#pragma comment(linker, "/alternatename:?SetPredicate@CEntityScriptBase@@QAEXABVCPredicateBase@NScript@@@Z=@SetPredicate@12")
#pragma comment(linker, "/alternatename:?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDW4ETextGroupSelectionMethod@@_N33@Z=@E9@32")
#pragma comment(linker, "/alternatename:?StopFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=@E10@12")
#pragma comment(linker, "/alternatename:?pDSTGame@@3PAVCGameScriptInterfaceBase@@A=_g_dstGame")
#pragma comment(linker, "/alternatename:?pGlobalScriptDef@@3V?$CDefPointer@$$CBVCScriptDef@@@@A=_g_def")
#pragma comment(linker, "/alternatename:??1CEntityScriptBase@@UAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??RCIsThingAlive@NScript@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCEntityScriptBase@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCIsThingAlive@NScript@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCPredicateBase@NScript@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCScriptGameResourceObjectBase@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCScriptThing@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCSickChildsSister@CV_SickChildScript@NScript@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?AskHeroQuestion@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDABVCCharString@@22_N3@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ClearAllActionsIncludingLoopingAnimations@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Clone@CIsThingAlive@NScript@@UBEPAVCPredicateBase@2@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Converse@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@PBD@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?DecrementScriptCounter@CScriptThing@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?DropGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?FireProjectileWeaponAtTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?FollowPreCalculatedRoute@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@W4EScriptEntityMoveType@@_N2@Z=_Unexpected")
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
#pragma comment(linker, "/alternatename:?GetParentScript@CSickChildsSister@CV_SickChildScript@NScript@@UBEPAVCScriptBase@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetScriptCounter@CScriptThing@@UAEJXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IncrementScriptCounter@CScriptThing@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Init@CEntityScriptBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Init@CSickChildsSister@CV_SickChildScript@NScript@@EAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsAlive@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsAwareOfHero@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsBeingCarriedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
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
#pragma comment(linker, "/alternatename:?OnPersist@CSickChildsSister@CV_SickChildScript@NScript@@EAEXAAVCPersistContext@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?OnPredicateFail@CEntityScriptBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?PerformExpression@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@ABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?PlayCombatAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@_N11111@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?PlayLoopingAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@J_N111111@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetActivationTriggerStatus@CScriptThing@@UAEX_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetAsUsable@CScriptThing@@UAEX_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetDataString@CScriptThing@@UAEXABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetFriendsWithEverythingFlag@CScriptThing@@UAEX_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetToKillOnLevelUnload@CScriptThing@@UAEX_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@KW4ETextGroupSelectionMethod@@_N22@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SummonerLightningOrbAttackTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?UnsheatheWeapons@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?UpdateThingAttachment@CScriptThing@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Validate@CBaseObject@@UBEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Validate@CScriptGameResourceObjectScriptedThingBase@@MBEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Wait@CScriptGameResourceObjectScriptedThingBase@@UAEXM@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?WaitForEntityToFinishPerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?WaitWhilePerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:@Row@8=?Main@CSickChildsSister@CV_SickChildScript@NScript@@EAEXXZ")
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
extern "C" void __cdecl Unexpected() { printf("00ec68a0_TEST FAIL unexpected call after: %s\n", g_logEnd > 300 ? g_log + g_logEnd - 300 : g_log); Stop(); }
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
extern "C" int __cdecl rand() { Begin("rand", 0); End(); return Answer("rand", 0); }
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
static void __fastcall G360(void* self, int, const Thing& a0, int a1, int a2, int a3) { if (self != &g_game) Unexpected(); Begin("SetThingHasInformation", 0); LogThing(&a0); Log(", "); LogBool(a1); Log(", "); LogBool(a2); Log(", "); LogBool(a3); End(); }
static void __fastcall G361(void* self, int, const Thing& a0) { if (self != &g_game) Unexpected(); Begin("ClearThingHasInformation", 0); LogThing(&a0); End(); }
static long __fastcall G364(void* self, int, const Thing& a0, int a1, int a2) { if (self != &g_game) Unexpected(); Begin("AddNewConversation", 0); LogThing(&a0); Log(", "); LogBool(a1); Log(", "); LogBool(a2); End(); return Answer("AddNewConversation", 0); }
static void __fastcall G365(void* self, int, long a0, const Thing& a1) { if (self != &g_game) Unexpected(); Begin("AddPersonToConversation", 0); LogLong(a0); Log(", "); LogThing(&a1); End(); }
static void __fastcall G366(void* self, int, long a0, const Str& a1, int a2, const Thing& a3, const Thing& a4) { if (self != &g_game) Unexpected(); Begin("AddLineToConversation", 0); LogLong(a0); Log(", "); LogText(Text(a1)); Log(", "); LogBool(a2); Log(", "); LogThing(&a3); Log(", "); LogThing(&a4); End(); }
static void __fastcall G370(void* self, int, const Str& a0, void* a1) { if (self != &g_game) Unexpected(); Begin("StartMovieSequence", 0); LogText(Text(a0)); Log(", "); LogPlace(a1); End(); Bind(a1, &g_movie); }
static void __fastcall G371(void* self, int, int a0) { if (self != &g_game) Unexpected(); Begin("FixMovieSequenceCamera", 0); LogBool(a0); End(); }
static void __fastcall G376(void* self, int, float a0) { if (self != &g_game) Unexpected(); Begin("Pause", 0); LogFloat(a0); End(); }
static void __fastcall G379(void* self, int, int a0) { if (self != &g_game) Unexpected(); Begin("PauseAllNonScriptedEntities", 0); LogBool(a0); End(); }
static void __fastcall G414(void* self, int, const Str& a0, const Thing& a1, float a2, long a3, long a4) { if (self != &g_game) Unexpected(); Begin("CameraUseCameraPoint", 0); LogText(Text(a0)); Log(", "); LogThing(&a1); Log(", "); LogFloat(a2); Log(", "); LogLong(a3); Log(", "); LogLong(a4); End(); }
static void __fastcall G467(void* self, int, const Thing& a0, const Thing& a1) { if (self != &g_game) Unexpected(); Begin("EntitySetRangedTarget", 0); LogThing(&a0); Log(", "); LogThing(&a1); End(); }
static void __fastcall G468(void* self, int, const Thing& a0) { if (self != &g_game) Unexpected(); Begin("EntityClearRangedTarget", 0); LogThing(&a0); End(); }
static void __fastcall G475(void* self, int, const Thing& a0, const Thing& a1, int a2) { if (self != &g_game) Unexpected(); Begin("EntitySetFacingAngleTowardsThing", 0); LogThing(&a0); Log(", "); LogThing(&a1); Log(", "); LogBool(a2); End(); }
static void* __fastcall T6(void* self, int) { Begin("GetPos", self); End(); static Vec place = { 4, 5, 6 }; return (void*)&place; }
static bool __fastcall T21(void* self, int, const Str& a0) { Begin("MsgIsHitBy", self); LogText(Text(a0)); End(); return Answer("MsgIsHitBy", 0) != 0; }
static bool __fastcall T27(void* self, int, const Str& a0) { Begin("MsgIsTalkedToBy", self); LogText(Text(a0)); End(); return Answer("MsgIsTalkedToBy", 0) != 0; }
static bool __fastcall T41(void* self, int, long a0, const Str& a1) { Begin("MsgIsHitBySpecialAbilityFrom", self); LogLong(a0); Log(", "); LogText(Text(a1)); End(); return Answer("MsgIsHitBySpecialAbilityFrom", 0) != 0; }
static bool __fastcall T42(void* self, int, const Str& a0) { Begin("MsgIsHitByAnySpecialAbilityFrom", self); LogText(Text(a0)); End(); return Answer("MsgIsHitByAnySpecialAbilityFrom", 0) != 0; }
static void __fastcall H4(void* self, int, const Vec& a0, float a1, long a2, int a3, int a4) { Begin("MoveToPosition", self); LogVec(a0); Log(", "); LogFloat(a1); Log(", "); LogLong(a2); Log(", "); LogBool(a3); Log(", "); LogBool(a4); End(); }
static void __fastcall H7(void* self, int, const Thing& a0, float a1, int a2) { Begin("FollowThing", self); LogThing(&a0); Log(", "); LogFloat(a1); Log(", "); LogBool(a2); End(); }
static void __fastcall H8(void* self, int, const Thing& a0) { Begin("StopFollowingThing", self); LogThing(&a0); End(); }
static void __fastcall H10(void* self, int) { Begin("ClearCommands", self); End(); }
static void* __fastcall H12(void* self, int, void* result) { Begin("GetScriptThing", self); End(); Make((Thing*)result, "GetScriptThing"); return result; }
static void __fastcall H13(void* self, int, const Thing& a0, const char* a1, long a2, int a3, int a4, int a5) { Begin("Speak", self); LogThing(&a0); Log(", "); LogText(a1); Log(", "); LogLong(a2); Log(", "); LogBool(a3); Log(", "); LogBool(a4); Log(", "); LogBool(a5); End(); }
static void __fastcall H14(void* self, int, const Thing& a0, long a1, long a2, int a3, int a4, int a5) { Begin("Speak", self); LogThing(&a0); Log(", "); LogLong(a1); Log(", "); LogLong(a2); Log(", "); LogBool(a3); Log(", "); LogBool(a4); Log(", "); LogBool(a5); End(); }
static void __fastcall H18(void* self, int, const Str& a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7) { Begin("PlayAnimation", self); LogText(Text(a0)); Log(", "); LogBool(a1); Log(", "); LogBool(a2); Log(", "); LogBool(a3); Log(", "); LogBool(a4); Log(", "); LogBool(a5); Log(", "); LogBool(a6); Log(", "); LogBool(a7); End(); }
static void __fastcall H21(void* self, int) { Begin("ClearAllActions", self); End(); }
static bool __fastcall H26(void* self, int) { Begin("IsPerformingScriptTask", self); End(); return Answer("IsPerformingScriptTask", 0) != 0; }
extern "C" void __fastcall E1(void* self, int) { Begin("ClearAllActions", self); End(); }
extern "C" void __fastcall E2(void* self, int) { Begin("ClearCommands", self); End(); }
extern "C" void __fastcall E3(void* self, int, const Thing& a0, float a1, int a2) { Begin("FollowThing", self); LogThing(&a0); Log(", "); LogFloat(a1); Log(", "); LogBool(a2); End(); }
extern "C" float __fastcall E4(const Thing& a0, const Thing& a1) { Begin("GetDistanceBetweenThings", 0); LogThing(&a0); Log(", "); LogThing(&a1); End(); return (float)Answer("GetDistanceBetweenThings", 0); }
extern "C" bool __fastcall E5(const Thing& a0, const Thing& a1, float a2) { Begin("IsDistanceBetweenThingsUnder", 0); LogThing(&a0); Log(", "); LogThing(&a1); Log(", "); LogFloat(a2); End(); return Answer("IsDistanceBetweenThingsUnder", 0) != 0; }
extern "C" bool __fastcall E6(void* self, int) { Begin("IsPerformingScriptTask", self); End(); return Answer("IsPerformingScriptTask", 0) != 0; }
extern "C" void __fastcall E7(void* self, int, const Vec& a0, float a1, long a2, int a3, int a4) { Begin("MoveToPosition", self); LogVec(a0); Log(", "); LogFloat(a1); Log(", "); LogLong(a2); Log(", "); LogBool(a3); Log(", "); LogBool(a4); End(); }
extern "C" void __fastcall E8(void* self, int, const Str& a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7) { Begin("PlayAnimation", self); LogText(Text(a0)); Log(", "); LogBool(a1); Log(", "); LogBool(a2); Log(", "); LogBool(a3); Log(", "); LogBool(a4); Log(", "); LogBool(a5); Log(", "); LogBool(a6); Log(", "); LogBool(a7); End(); }
extern "C" void __fastcall E9(void* self, int, const Thing& a0, const char* a1, long a2, int a3, int a4, int a5) { Begin("Speak", self); LogThing(&a0); Log(", "); LogText(a1); Log(", "); LogLong(a2); Log(", "); LogBool(a3); Log(", "); LogBool(a4); Log(", "); LogBool(a5); End(); }
extern "C" void __fastcall E10(void* self, int, const Thing& a0) { Begin("StopFollowingThing", self); LogThing(&a0); End(); }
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
    g_gameTable[360] = (void*)&G360;
    g_gameTable[361] = (void*)&G361;
    g_gameTable[364] = (void*)&G364;
    g_gameTable[365] = (void*)&G365;
    g_gameTable[366] = (void*)&G366;
    g_gameTable[370] = (void*)&G370;
    g_gameTable[371] = (void*)&G371;
    g_gameTable[376] = (void*)&G376;
    g_gameTable[379] = (void*)&G379;
    g_gameTable[414] = (void*)&G414;
    g_gameTable[467] = (void*)&G467;
    g_gameTable[468] = (void*)&G468;
    g_gameTable[475] = (void*)&G475;
    g_thingTable[6] = (void*)&T6;
    g_thingTable[21] = (void*)&T21;
    g_thingTable[27] = (void*)&T27;
    g_thingTable[41] = (void*)&T41;
    g_thingTable[42] = (void*)&T42;
    g_handleTable[4] = (void*)&H4;
    g_handleTable[7] = (void*)&H7;
    g_handleTable[8] = (void*)&H8;
    g_handleTable[10] = (void*)&H10;
    g_handleTable[12] = (void*)&H12;
    g_handleTable[13] = (void*)&H13;
    g_handleTable[14] = (void*)&H14;
    g_handleTable[18] = (void*)&H18;
    g_handleTable[21] = (void*)&H21;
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
    if (strcmp(g_log, want)) { for (i = 0; g_log[i] && g_log[i] == want[i]; ++i) { } printf("00ec68a0_TEST FAIL %s at %d\n  ran      %.300s\n  expected %.300s\n", what, i, g_log + (i > 60 ? i - 60 : 0), want + (i > 60 ? i - 60 : 0)); return 1; }
    strcpy(full, g_log);
    for (k = 1; k < stopAt; ++k) {
        int seen = 0; for (i = 0; full[i] && seen < k; ++i) if (full[i] == '?') ++seen;
        if (seen < k) break;
        while (tails[t].To < k) ++t;
        Run(rules, count, k); if (full[i] == ' ') ++i;
        if (strncmp(g_log, full, i) || g_checks != k || strcmp(g_log + i, tails[t].Log)) { printf("00ec68a0_TEST FAIL %s, thread ends at question %d: %.300s, expected %.300s\n", what, k, g_log + i, tails[t].Log); return 1; }
    }
    return 0;
}
int main()
{
    static const Rule Rules1[] = { { "D+74cq", 0, 0, 3 }, { "P+68", 0, 0, 0 }, { "RegisterTimer", 1, 1, 7 }, { "MsgIsHitBy", 1, 99, 1 }, { "MsgIsTalkedToBy", 2, 2, 1 } };
    static const Tail Tails1[] = { { 1, 3, "" }, { 4, 7, "DeregisterTimer(7) " }, { 8, 8, "PauseAllNonScriptedEntities(false) DeregisterTimer(7) " }, { 9, 10, "DeregisterTimer(7) " }, { 11, 11, "PauseAllNonScriptedEntities(false) DeregisterTimer(7) " }, { 12, 15, "DeregisterTimer(0) DeregisterTimer(7) " }, { 16, 16, "PauseAllNonScriptedEntities(false) DeregisterTimer(0) DeregisterTimer(7) " }, { 17, 21, "DeregisterTimer(0) DeregisterTimer(7) " }, { 22, 22, "PauseAllNonScriptedEntities(false) DeregisterTimer(0) DeregisterTimer(7) " }, { 23, 27, "DeregisterTimer(0) DeregisterTimer(7) " }, { 28, 28, "PauseAllNonScriptedEntities(false) DeregisterTimer(0) DeregisterTimer(7) " }, { 29, 33, "DeregisterTimer(0) DeregisterTimer(7) " }, { 34, 34, "PauseAllNonScriptedEntities(false) DeregisterTimer(0) DeregisterTimer(7) " }, { 35, 39, "DeregisterTimer(0) DeregisterTimer(7) " }, { 999, 999, "" } };
    if (Go("scenario 1", Rules1, 5, 40,
        "Predicate(alive Me) F ? &0.IsValid() StartScriptingEntity(Me, &0, 4) ? ? GetHero() &0.FollowThing(Hero, 1, true) RegisterTimer() "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(7) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(7, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? GetHero() &0.StopFollowingThing(Hero) StartMovieSequence('', &1) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_ON_HIT', 2, false, true, "
        "false) &0.IsPerformingScriptTask() ? GetHero() &0.FollowThing(Hero, 1, true) PauseAllNonScriptedEntities(false) "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? GetHero() &0.StopFollowingThing(Hero) ? FixMovieSequenceCamera(true) CameraUseCameraPoint('CAM_SC_GIRL', Me, "
        "-1, 0, -1) StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_SISTER_TOLD_TO_FOLLOW_20', 0, false, true, false) &0.IsPerformingScriptTask() ? FixMovieSequenceCamera(false) "
        "PauseAllNonScriptedEntities(false) GetThingWithScriptName('SickChildsMother') SetThingHasInformation(Me, false, false, false) RegisterTimer() "
        "&0.ClearCommands() SickChildsMother.GetPos() &0.MoveToPosition(4/5/6, 1, 1, false, true) IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? "
        "GetDistanceBetweenThings(Me, SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, "
        "Hero, 15) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 11) ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? "
        "&0.ClearCommands() StartMovieSequence('', &2) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_SISTER_ON_HIT', 2, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) "
        "IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? GetDistanceBetweenThings(Me, SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, "
        "SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 15) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 11) ? ? &0.ClearCommands() "
        "SickChildsMother.GetPos() &0.MoveToPosition(4/5/6, 1, 1, false, true) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? "
        "&0.ClearCommands() StartMovieSequence('', &2) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_SISTER_ON_HIT', 2, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) "
        "IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? GetDistanceBetweenThings(Me, SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, "
        "SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 15) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 11) ? ? &0.ClearCommands() "
        "SickChildsMother.GetPos() &0.MoveToPosition(4/5/6, 1, 1, false, true) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? "
        "&0.ClearCommands() StartMovieSequence('', &2) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_SISTER_ON_HIT', 2, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) "
        "IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? GetDistanceBetweenThings(Me, SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, "
        "SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 15) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 11) ? ? &0.ClearCommands() "
        "SickChildsMother.GetPos() &0.MoveToPosition(4/5/6, 1, 1, false, true) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? "
        "&0.ClearCommands() StartMovieSequence('', &2) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_SISTER_ON_HIT', 2, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) "
        "IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? GetDistanceBetweenThings(Me, SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, "
        "SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 15) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 11) ? ? &0.ClearCommands() "
        "SickChildsMother.GetPos() &0.MoveToPosition(4/5/6, 1, 1, false, true) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? "
        "&0.ClearCommands() StartMovieSequence('', &2) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_SISTER_ON_HIT', 2, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) DeregisterTimer(0) "
        "DeregisterTimer(7) ", Tails1)) return 1;
    static const Rule Rules2[] = { { "D+74cq", 0, 0, 3 }, { "P+6a", 0, 0, 1 }, { "MsgIsTalkedToBy", 4, 99, 1 } };
    static const Tail Tails2[] = { { 1, 8, "" }, { 9, 9, "PauseAllNonScriptedEntities(false) " }, { 10, 12, "" }, { 13, 13, "PauseAllNonScriptedEntities(false) " }, { 14, 16, "" }, { 17, 17, "PauseAllNonScriptedEntities(false) " }, { 18, 20, "" }, { 21, 21, "PauseAllNonScriptedEntities(false) " }, { 22, 24, "" }, { 25, 25, "PauseAllNonScriptedEntities(false) " }, { 26, 28, "" }, { 29, 29, "PauseAllNonScriptedEntities(false) " }, { 30, 32, "" }, { 33, 33, "PauseAllNonScriptedEntities(false) " }, { 34, 36, "" }, { 37, 37, "PauseAllNonScriptedEntities(false) " }, { 38, 39, "" }, { 999, 999, "" } };
    if (Go("scenario 2", Rules2, 3, 40,
        "Predicate(alive Me) F ? &0.IsValid() StartScriptingEntity(Me, &0, 4) ? ClearThingHasInformation(Me) ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? ? "
        "TextEntryExists('TEXT_QST_B10_SISTER_REMINDER_POSTINTRO_10') StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() "
        "GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_REMINDER_POSTINTRO_10', 0, false, true, false) &0.IsPerformingScriptTask() ? "
        "PauseAllNonScriptedEntities(false) Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? ? TextEntryExists('TEXT_QST_B10_SISTER_REMINDER_POSTINTRO_20') StartMovieSequence('', &1) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_REMINDER_POSTINTRO_10', 0, "
        "false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? ? "
        "TextEntryExists('TEXT_QST_B10_SISTER_REMINDER_POSTINTRO_20') StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() "
        "GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_REMINDER_POSTINTRO_10', 0, false, true, false) &0.IsPerformingScriptTask() ? "
        "PauseAllNonScriptedEntities(false) Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? ? TextEntryExists('TEXT_QST_B10_SISTER_REMINDER_POSTINTRO_20') StartMovieSequence('', &1) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_REMINDER_POSTINTRO_10', 0, "
        "false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? ? "
        "TextEntryExists('TEXT_QST_B10_SISTER_REMINDER_POSTINTRO_20') StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() "
        "GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_REMINDER_POSTINTRO_10', 0, false, true, false) &0.IsPerformingScriptTask() ? "
        "PauseAllNonScriptedEntities(false) Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? ? TextEntryExists('TEXT_QST_B10_SISTER_REMINDER_POSTINTRO_20') StartMovieSequence('', &1) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_REMINDER_POSTINTRO_10', 0, "
        "false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? ? "
        "TextEntryExists('TEXT_QST_B10_SISTER_REMINDER_POSTINTRO_20') StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() "
        "GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_REMINDER_POSTINTRO_10', 0, false, true, false) &0.IsPerformingScriptTask() ? "
        "PauseAllNonScriptedEntities(false) Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? ? TextEntryExists('TEXT_QST_B10_SISTER_REMINDER_POSTINTRO_20') StartMovieSequence('', &1) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_REMINDER_POSTINTRO_10', 0, "
        "false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? ? ", Tails2)) return 1;
    static const Rule Rules3[] = { { "D+74cq", 0, 0, 3 }, { "RegisterTimer", 1, 1, 1 } };
    static const Tail Tails3[] = { { 1, 3, "" }, { 4, 23, "DeregisterTimer(1) " }, { 999, 999, "" } };
    if (Go("scenario 3", Rules3, 2, 24,
        "Predicate(alive Me) F ? &0.IsValid() StartScriptingEntity(Me, &0, 4) ? ? GetHero() &0.FollowThing(Hero, 1, true) RegisterTimer() "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(1) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(1, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(1) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(1, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(1) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(1, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(1) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(1, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(1) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(1, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(1) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(1, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(1) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? DeregisterTimer(1) ", Tails3)) return 1;
    static const Rule Rules4[] = { { "D+74cq", 0, 0, 3 }, { "StartScriptingEntity", 1, 99, 0 } };
    static const Tail Tails4[] = { { 1, 23, "" }, { 999, 999, "" } };
    if (Go("scenario 4", Rules4, 2, 24,
        "Predicate(alive Me) F ? &0.IsValid() StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? "
        "StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? "
        "StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? "
        "StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? "
        "StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? "
        "StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? ", Tails4)) return 1;
    static const Rule Rules5[] = { { "D+74cq", 0, 0, 3 }, { "P+68", 0, 0, 0 }, { "RegisterTimer", 1, 1, 5 }, { "IsPerformingScriptTask", 1, 99, 1 } };
    static const Tail Tails5[] = { { 1, 3, "" }, { 4, 39, "DeregisterTimer(5) " }, { 999, 999, "" } };
    if (Go("scenario 5", Rules5, 4, 40,
        "Predicate(alive Me) F ? &0.IsValid() StartScriptingEntity(Me, &0, 4) ? ? GetHero() &0.FollowThing(Hero, 1, true) RegisterTimer() "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(5) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? DeregisterTimer(5) ", Tails5)) return 1;
    static const Rule Rules6[] = { { "D+74cq", 0, 0, 3 }, { "MsgIsHitByAnySpecialAbilityFrom", 1, 1, 1 } };
    static const Tail Tails6[] = { { 1, 3, "" }, { 4, 7, "DeregisterTimer(0) " }, { 8, 8, "PauseAllNonScriptedEntities(false) DeregisterTimer(0) " }, { 9, 23, "DeregisterTimer(0) " }, { 999, 999, "" } };
    if (Go("scenario 6", Rules6, 2, 24,
        "Predicate(alive Me) F ? &0.IsValid() StartScriptingEntity(Me, &0, 4) ? ? GetHero() &0.FollowThing(Hero, 1, true) RegisterTimer() "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(0, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitBySpecialAbilityFrom(14, 'SCRIPT_NAME_HERO') ? GetHero() &0.StopFollowingThing(Hero) StartMovieSequence('', &1) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_ON_HIT', 2, false, true, "
        "false) &0.IsPerformingScriptTask() ? GetHero() &0.FollowThing(Hero, 1, true) PauseAllNonScriptedEntities(false) "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(0, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(0, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(0, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(0, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(0, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? DeregisterTimer(0) ", Tails6)) return 1;
    static const Rule Rules7[] = { { "D+74cq", 0, 0, 3 }, { "P+68", 0, 0, 0 }, { "RegisterTimer", 1, 1, 7 }, { "MsgIsHitBy", 1, 99, 1 }, { "IsPerformingScriptTask", 4, 99, 1 } };
    static const Tail Tails7[] = { { 1, 3, "" }, { 4, 7, "DeregisterTimer(7) " }, { 8, 8, "PauseAllNonScriptedEntities(false) DeregisterTimer(7) " }, { 9, 12, "DeregisterTimer(7) " }, { 13, 39, "PauseAllNonScriptedEntities(false) DeregisterTimer(7) " }, { 999, 999, "" } };
    if (Go("scenario 7", Rules7, 5, 40,
        "Predicate(alive Me) F ? &0.IsValid() StartScriptingEntity(Me, &0, 4) ? ? GetHero() &0.FollowThing(Hero, 1, true) RegisterTimer() "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(7) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(7, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? GetHero() &0.StopFollowingThing(Hero) StartMovieSequence('', &1) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_ON_HIT', 2, false, true, "
        "false) &0.IsPerformingScriptTask() ? GetHero() &0.FollowThing(Hero, 1, true) PauseAllNonScriptedEntities(false) "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(7) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(7, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? GetHero() &0.StopFollowingThing(Hero) StartMovieSequence('', &1) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_ON_HIT', 2, false, true, "
        "false) &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "PauseAllNonScriptedEntities(false) DeregisterTimer(7) ", Tails7)) return 1;
    static const Rule Rules8[] = { { "D+74cq", 0, 0, 3 }, { "rand", 1, 1, 100 }, { "RegisterTimer", 1, 1, 1000 }, { "IsActiveThreadTerminating", 1, 1, 1 }, { "MsgIsTalkedToBy", 1, 3, 1 }, { "S+1c", 4, 0, 1 }, { "GetTimer", 1, 1, 7 }, { "StartScriptingEntity", 1, 1, 1 }, { "S+1c", 5, 0, 2 }, { "RegisterTimer", 2, 2, 5 }, { "S+1c", 9, 0, 2 }, { "P+6a", 9, 0, 3 }, { "IsPerformingScriptTask", 1, 100, 1 } };
    static const Tail Tails8[] = { { 1, 3, "" }, { 4, 5, "DeregisterTimer(1000) " }, { 6, 39, "PauseAllNonScriptedEntities(false) DeregisterTimer(1000) " }, { 999, 999, "" } };
    if (Go("scenario 8", Rules8, 13, 40,
        "Predicate(alive Me) F ? &0.IsValid() StartScriptingEntity(Me, &0, 4) ? ? GetHero() &0.FollowThing(Hero, 1, true) RegisterTimer() "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? GetHero() &0.StopFollowingThing(Hero) ? FixMovieSequenceCamera(true) CameraUseCameraPoint('CAM_SC_GIRL', Me, "
        "-1, 0, -1) StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_SISTER_TOLD_TO_FOLLOW_20', 0, false, true, false) &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? PauseAllNonScriptedEntities(false) DeregisterTimer(1000) ", Tails8)) return 1;
    static const Rule Rules9[] = { { "D+74cq", 0, 0, 3 }, { "MsgIsTalkedToBy", 1, 100, 1 }, { "TextEntryExists", 1, 100, 0 }, { "GetHealth", 8, 8, 2 }, { "P+6a", 0, 0, 0 }, { "RegisterTimer", 1, 3, 7 }, { "TextEntryExists", 3, 3, 0 }, { "GetDistanceBetweenThings", 2, 3, 20 }, { "IsDistanceBetweenThingsUnder", 5, 5, 1 }, { "IsActiveThreadTerminating", 1, 1, 0 }, { "IsPerformingScriptTask", 2, 101, 1 }, { "rand", 1, 3, 1 }, { "AddNewConversation", 1, 3, 4 } };
    static const Tail Tails9[] = { { 1, 3, "" }, { 4, 5, "DeregisterTimer(7) " }, { 6, 6, "PauseAllNonScriptedEntities(false) DeregisterTimer(7) " }, { 7, 54, "DeregisterTimer(7) DeregisterTimer(7) " }, { 999, 999, "" } };
    if (Go("scenario 9", Rules9, 13, 55,
        "Predicate(alive Me) F ? &0.IsValid() StartScriptingEntity(Me, &0, 4) ? ? GetHero() &0.FollowThing(Hero, 1, true) RegisterTimer() "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? GetHero() &0.StopFollowingThing(Hero) ? FixMovieSequenceCamera(true) CameraUseCameraPoint('CAM_SC_GIRL', Me, "
        "-1, 0, -1) StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_SISTER_TOLD_TO_FOLLOW_20', 0, false, true, false) &0.IsPerformingScriptTask() ? FixMovieSequenceCamera(false) "
        "PauseAllNonScriptedEntities(false) GetThingWithScriptName('SickChildsMother') SetThingHasInformation(Me, false, false, false) RegisterTimer() "
        "&0.ClearCommands() SickChildsMother.GetPos() &0.MoveToPosition(4/5/6, 1, 1, false, true) IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? "
        "GetDistanceBetweenThings(Me, SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, "
        "Hero, 15) ? &0.ClearCommands() &0.ClearAllActions() ? GetHero() EntitySetFacingAngleTowardsThing(Me, Hero, false) AddNewConversation(Me, false, "
        "false) GetHero() AddPersonToConversation(4, Hero) GetHero() AddLineToConversation(4, 'TEXT_QST_B10_SISTER_THIS_WAY', false, Me, Hero) "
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
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? DeregisterTimer(7) DeregisterTimer(7) ", Tails9)) return 1;
    static const Rule Rules10[] = { { "D+74cq", 0, 0, 3 }, { "IsPerformingScriptTask", 1, 2, 1 }, { "RegisterTimer", 2, 2, 5 }, { "MsgIsTalkedToBy", 2, 2, 1 }, { "GetTimer", 8, 8, 0 }, { "MsgIsTalkedToBy", 1, 100, 1 }, { "MsgIsHitBy", 4, 4, 1 }, { "StartScriptingEntity", 5, 7, 1 }, { "P+6a", 9, 0, 3 }, { "MsgIsHitBySpecialAbilityFrom", 5, 5, 1 }, { "MsgIsHitBy", 1, 1, 0 }, { "GetDistanceBetweenThings", 2, 2, 20 }, { "P+68", 4, 0, 1 } };
    static const Tail Tails10[] = { { 1, 3, "" }, { 4, 5, "DeregisterTimer(0) " }, { 6, 8, "PauseAllNonScriptedEntities(false) DeregisterTimer(0) " }, { 9, 19, "DeregisterTimer(5) DeregisterTimer(0) " }, { 20, 20, "PauseAllNonScriptedEntities(false) DeregisterTimer(5) DeregisterTimer(0) " }, { 21, 25, "DeregisterTimer(5) DeregisterTimer(0) " }, { 26, 26, "PauseAllNonScriptedEntities(false) DeregisterTimer(5) DeregisterTimer(0) " }, { 27, 29, "DeregisterTimer(5) DeregisterTimer(0) " }, { 999, 999, "" } };
    if (Go("scenario 10", Rules10, 13, 30,
        "Predicate(alive Me) F ? &0.IsValid() StartScriptingEntity(Me, &0, 4) ? ? GetHero() &0.FollowThing(Hero, 1, true) RegisterTimer() "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? GetHero() &0.StopFollowingThing(Hero) ? FixMovieSequenceCamera(true) CameraUseCameraPoint('CAM_SC_GIRL', Me, "
        "-1, 0, -1) StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_SISTER_TOLD_TO_FOLLOW_20', 0, false, true, false) &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() ? FixMovieSequenceCamera(false) PauseAllNonScriptedEntities(false) GetThingWithScriptName('SickChildsMother') "
        "SetThingHasInformation(Me, false, false, false) RegisterTimer() &0.ClearCommands() SickChildsMother.GetPos() &0.MoveToPosition(4/5/6, 1, 1, false, "
        "true) IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? GetDistanceBetweenThings(Me, SickChildsMother) GetHero() "
        "GetDistanceBetweenThings(Hero, SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 15) ? &0.ClearCommands() &0.ClearAllActions() ? "
        "GetHero() EntitySetFacingAngleTowardsThing(Me, Hero, false) AddNewConversation(Me, false, false) GetHero() AddPersonToConversation(0, Hero) GetHero() "
        "AddLineToConversation(0, 'TEXT_QST_B10_SISTER_THIS_WAY', false, Me, Hero) &0.IsPerformingScriptTask() ? Pause(0.800000012) "
        "&0.PlayAnimation('STANDARD_WAVE', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(5, 5) GetTimer(5) ? "
        "IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? GetDistanceBetweenThings(Me, SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, "
        "SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 15) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 11) ? ? &0.ClearCommands() "
        "SickChildsMother.GetPos() &0.MoveToPosition(4/5/6, 1, 1, false, true) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.ClearCommands() "
        "StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_SISTER_THIS_WAY', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? "
        "GetDistanceBetweenThings(Me, SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, "
        "Hero, 15) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 11) ? ? &0.ClearCommands() SickChildsMother.GetPos() &0.MoveToPosition(4/5/6, 1, 1, "
        "false, true) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.ClearCommands() StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) "
        "&0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_THIS_WAY', 0, false, true, false) &0.IsPerformingScriptTask() ? "
        "PauseAllNonScriptedEntities(false) Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') "
        "IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? GetDistanceBetweenThings(Me, SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, "
        "SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 15) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 11) ? ? DeregisterTimer(5) "
        "DeregisterTimer(0) ", Tails10)) return 1;
    static const Rule Rules11[] = { { "D+74cq", 0, 0, 3 }, { "rand", 1, 1, 100 }, { "RegisterTimer", 1, 1, 2 }, { "IsActiveThreadTerminating", 1, 1, 1 }, { "MsgIsTalkedToBy", 1, 3, 1 }, { "S+1c", 4, 0, 1 }, { "GetTimer", 1, 1, 7 }, { "GetDistanceBetweenThings", 3, 3, 3 }, { "GetDistanceBetweenThings", 2, 101, 9 }, { "AddNewConversation", 1, 100, 8 }, { "P+68", 0, 0, 2 }, { "IsDistanceBetweenThingsUnder", 3, 5, 1 } };
    static const Tail Tails11[] = { { 1, 3, "" }, { 4, 5, "DeregisterTimer(2) " }, { 6, 6, "PauseAllNonScriptedEntities(false) DeregisterTimer(2) " }, { 7, 12, "DeregisterTimer(0) DeregisterTimer(2) " }, { 13, 15, "S+1c=1 " }, { 16, 16, "PauseAllNonScriptedEntities(false) S+1c=1 " }, { 17, 19, "S+1c=1 " }, { 20, 20, "PauseAllNonScriptedEntities(false) S+1c=1 " }, { 21, 29, "" }, { 999, 999, "" } };
    if (Go("scenario 11", Rules11, 12, 30,
        "Predicate(alive Me) F ? &0.IsValid() StartScriptingEntity(Me, &0, 4) ? ? GetHero() &0.FollowThing(Hero, 1, true) RegisterTimer() "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? GetHero() &0.StopFollowingThing(Hero) ? FixMovieSequenceCamera(true) CameraUseCameraPoint('CAM_SC_GIRL', Me, "
        "-1, 0, -1) StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_SISTER_TOLD_TO_FOLLOW_20', 0, false, true, false) &0.IsPerformingScriptTask() ? FixMovieSequenceCamera(false) "
        "PauseAllNonScriptedEntities(false) GetThingWithScriptName('SickChildsMother') SetThingHasInformation(Me, false, false, false) RegisterTimer() "
        "&0.ClearCommands() SickChildsMother.GetPos() &0.MoveToPosition(4/5/6, 1, 1, false, true) IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? "
        "GetDistanceBetweenThings(Me, SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, "
        "Hero, 15) ? &0.ClearCommands() &0.ClearAllActions() ? GetHero() EntitySetFacingAngleTowardsThing(Me, Hero, false) AddNewConversation(Me, false, "
        "false) GetHero() AddPersonToConversation(8, Hero) GetHero() AddLineToConversation(8, 'TEXT_QST_B10_SISTER_THIS_WAY', false, Me, Hero) "
        "&0.IsPerformingScriptTask() ? Pause(0.800000012) &0.PlayAnimation('STANDARD_WAVE', false, false, false, true, false, false, false) "
        "&0.IsPerformingScriptTask() ? SetTimer(0, 5) GetTimer(0) IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) ? DeregisterTimer(0) "
        "DeregisterTimer(2) ClearThingHasInformation(Me) ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? ? StartMovieSequence('', &2) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_THANKS', 0, false, true, "
        "false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? ? StartMovieSequence('', &2) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_THANKS', 0, false, true, "
        "false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? ", Tails11)) return 1;
    static const Rule Rules12[] = { { "D+74cq", 0, 0, 3 }, { "MsgIsTalkedToBy", 5, 104, 1 }, { "IsDistanceBetweenThingsUnder", 2, 101, 1 }, { "S+1c", 5, 0, 0 }, { "IsPerformingScriptTask", 6, 8, 1 } };
    static const Tail Tails12[] = { { 1, 3, "" }, { 4, 17, "DeregisterTimer(0) " }, { 18, 18, "PauseAllNonScriptedEntities(false) DeregisterTimer(0) " }, { 19, 22, "DeregisterTimer(0) DeregisterTimer(0) " }, { 23, 26, "PauseAllNonScriptedEntities(false) DeregisterTimer(0) DeregisterTimer(0) " }, { 27, 27, "DeregisterTimer(0) DeregisterTimer(0) " }, { 28, 30, "S+1c=1 " }, { 31, 31, "PauseAllNonScriptedEntities(false) S+1c=1 " }, { 32, 34, "S+1c=1 " }, { 35, 35, "PauseAllNonScriptedEntities(false) S+1c=1 " }, { 36, 38, "S+1c=1 " }, { 39, 39, "PauseAllNonScriptedEntities(false) S+1c=1 " }, { 999, 999, "" } };
    if (Go("scenario 12", Rules12, 5, 40,
        "Predicate(alive Me) F ? &0.IsValid() StartScriptingEntity(Me, &0, 4) ? ? GetHero() &0.FollowThing(Hero, 1, true) RegisterTimer() "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(0, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(0, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(0, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(0, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? GetHero() &0.StopFollowingThing(Hero) ? FixMovieSequenceCamera(true) CameraUseCameraPoint('CAM_SC_GIRL', Me, "
        "-1, 0, -1) StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_SISTER_TOLD_TO_FOLLOW_20', 0, false, true, false) &0.IsPerformingScriptTask() ? FixMovieSequenceCamera(false) "
        "PauseAllNonScriptedEntities(false) GetThingWithScriptName('SickChildsMother') SetThingHasInformation(Me, false, false, false) RegisterTimer() "
        "&0.ClearCommands() SickChildsMother.GetPos() &0.MoveToPosition(4/5/6, 1, 1, false, true) IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? "
        "GetDistanceBetweenThings(Me, SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, "
        "Hero, 15) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 11) ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.ClearCommands() StartMovieSequence('', "
        "&1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_THIS_WAY', 0, false, "
        "true, false) &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() ? "
        "PauseAllNonScriptedEntities(false) Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') "
        "IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) ? DeregisterTimer(0) DeregisterTimer(0) ClearThingHasInformation(Me) ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? ? StartMovieSequence('', &2) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) "
        "GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_REMINDER', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? ? "
        "StartMovieSequence('', &2) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_SISTER_REMINDER', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? ? "
        "StartMovieSequence('', &2) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_SISTER_REMINDER', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? S+1c=1 ", Tails12)) return 1;
    static const Rule Rules13[] = { { "D+74cq", 0, 0, 3 }, { "MsgIsTalkedToBy", 5, 104, 1 }, { "IsDistanceBetweenThingsUnder", 2, 101, 1 }, { "RegisterTimer", 2, 3, 6 }, { "P+6a", 0, 0, 0 }, { "RegisterTimer", 1, 100, 8 }, { "IsPerformingScriptTask", 2, 101, 1 }, { "GetTimer", 1, 3, 2 }, { "rand", 1, 1, 12345 }, { "MsgIsTalkedToBy", 1, 1, 1 }, { "TextEntryExists", 2, 101, 0 }, { "MsgIsHitByAnySpecialAbilityFrom", 1, 1, 1 } };
    static const Tail Tails13[] = { { 1, 3, "" }, { 4, 5, "DeregisterTimer(8) " }, { 6, 6, "PauseAllNonScriptedEntities(false) DeregisterTimer(8) " }, { 7, 10, "DeregisterTimer(6) DeregisterTimer(8) " }, { 11, 54, "PauseAllNonScriptedEntities(false) DeregisterTimer(6) DeregisterTimer(8) " }, { 999, 999, "" } };
    if (Go("scenario 13", Rules13, 12, 55,
        "Predicate(alive Me) F ? &0.IsValid() StartScriptingEntity(Me, &0, 4) ? ? GetHero() &0.FollowThing(Hero, 1, true) RegisterTimer() "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? GetHero() &0.StopFollowingThing(Hero) ? FixMovieSequenceCamera(true) CameraUseCameraPoint('CAM_SC_GIRL', Me, "
        "-1, 0, -1) StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_SISTER_TOLD_TO_FOLLOW_20', 0, false, true, false) &0.IsPerformingScriptTask() ? FixMovieSequenceCamera(false) "
        "PauseAllNonScriptedEntities(false) GetThingWithScriptName('SickChildsMother') SetThingHasInformation(Me, false, false, false) RegisterTimer() "
        "&0.ClearCommands() SickChildsMother.GetPos() &0.MoveToPosition(4/5/6, 1, 1, false, true) IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? "
        "GetDistanceBetweenThings(Me, SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, "
        "Hero, 15) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 11) ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') Me.MsgIsHitBySpecialAbilityFrom(14, 'SCRIPT_NAME_HERO') ? &0.ClearCommands() "
        "StartMovieSequence('', &2) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_SISTER_ON_HIT', 2, false, true, false) &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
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
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? PauseAllNonScriptedEntities(false) DeregisterTimer(6) DeregisterTimer(8) ", Tails13)) return 1;
    static const Rule Rules14[] = { { "D+74cq", 0, 0, 3 }, { "MsgIsTalkedToBy", 5, 104, 1 }, { "IsDistanceBetweenThingsUnder", 2, 2, 0 }, { "S+1c", 5, 0, 0 }, { "IsPerformingScriptTask", 6, 8, 1 }, { "P+6a", 2, 0, 3 }, { "P+68", 2, 0, 1 }, { "P+6a", 9, 0, 1 } };
    static const Tail Tails14[] = { { 1, 3, "" }, { 4, 7, "DeregisterTimer(0) " }, { 8, 12, "" }, { 13, 13, "PauseAllNonScriptedEntities(false) " }, { 14, 16, "" }, { 17, 17, "PauseAllNonScriptedEntities(false) " }, { 18, 20, "" }, { 21, 21, "PauseAllNonScriptedEntities(false) " }, { 22, 24, "" }, { 25, 25, "PauseAllNonScriptedEntities(false) " }, { 26, 28, "" }, { 29, 32, "PauseAllNonScriptedEntities(false) " }, { 33, 35, "" }, { 36, 36, "PauseAllNonScriptedEntities(false) " }, { 37, 39, "" }, { 999, 999, "" } };
    if (Go("scenario 14", Rules14, 8, 40,
        "Predicate(alive Me) F ? &0.IsValid() StartScriptingEntity(Me, &0, 4) ? ? GetHero() &0.FollowThing(Hero, 1, true) RegisterTimer() "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(0, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? GetHero() &0.StopFollowingThing(Hero) DeregisterTimer(0) ClearThingHasInformation(Me) ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? ? StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) "
        "GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_THANKS', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? ? "
        "StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_SISTER_THANKS', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? ? "
        "StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_SISTER_THANKS', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? ? "
        "StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_SISTER_THANKS', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? ? "
        "StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_SISTER_THANKS', 0, false, true, false) &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? ? StartMovieSequence('', &1) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_THANKS', 0, false, true, "
        "false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? ? StartMovieSequence('', &1) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_THANKS', 0, false, true, "
        "false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) ", Tails14)) return 1;
    static const Rule Rules15[] = { { "D+74cq", 0, 0, 3 }, { "P+6a", 0, 0, 1 }, { "MsgIsHitByAnySpecialAbilityFrom", 1, 1, 1 } };
    static const Tail Tails15[] = { { 1, 4, "" }, { 5, 5, "PauseAllNonScriptedEntities(false) " }, { 6, 39, "" }, { 999, 999, "" } };
    if (Go("scenario 15", Rules15, 3, 40,
        "Predicate(alive Me) F ? &0.IsValid() StartScriptingEntity(Me, &0, 4) ? ClearThingHasInformation(Me) ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') Me.MsgIsHitBySpecialAbilityFrom(14, 'SCRIPT_NAME_HERO') ? "
        "StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_SISTER_ON_HIT', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) F ? "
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
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? ", Tails15)) return 1;
    static const Rule Rules16[] = { { "D+74cq", 0, 0, 3 }, { "S+1c", 0, 0, 3 } };
    static const Tail Tails16[] = { { 1, 23, "" }, { 999, 999, "" } };
    if (Go("scenario 16", Rules16, 2, 24,
        "Predicate(alive Me) F ? &0.IsValid() StartScriptingEntity(Me, &0, 4) ? ClearThingHasInformation(Me) ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? ", Tails16)) return 1;
    static const Rule Rules17[] = { { "D+74cq", 0, 0, 3 }, { "rand", 2, 2, 100 } };
    static const Tail Tails17[] = { { 1, 3, "" }, { 4, 23, "DeregisterTimer(0) " }, { 999, 999, "" } };
    if (Go("scenario 17", Rules17, 2, 24,
        "Predicate(alive Me) F ? &0.IsValid() StartScriptingEntity(Me, &0, 4) ? ? GetHero() &0.FollowThing(Hero, 1, true) RegisterTimer() "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(0, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c04', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(0, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(0, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(0, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(0, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(0, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? DeregisterTimer(0) ", Tails17)) return 1;
    static const Rule Rules18[] = { { "D+74cq", 0, 0, 3 }, { "P+68", 0, 0, 0 }, { "RegisterTimer", 1, 1, 7 }, { "MsgIsHitBy", 1, 99, 1 }, { "GetHealth", 2, 2, 0 } };
    static const Tail Tails18[] = { { 1, 3, "" }, { 4, 7, "DeregisterTimer(7) " }, { 8, 8, "PauseAllNonScriptedEntities(false) DeregisterTimer(7) " }, { 9, 16, "DeregisterTimer(7) " }, { 17, 17, "PauseAllNonScriptedEntities(false) DeregisterTimer(7) " }, { 18, 21, "DeregisterTimer(7) " }, { 22, 22, "PauseAllNonScriptedEntities(false) DeregisterTimer(7) " }, { 23, 26, "DeregisterTimer(7) " }, { 27, 27, "PauseAllNonScriptedEntities(false) DeregisterTimer(7) " }, { 28, 31, "DeregisterTimer(7) " }, { 32, 32, "PauseAllNonScriptedEntities(false) DeregisterTimer(7) " }, { 33, 36, "DeregisterTimer(7) " }, { 37, 37, "PauseAllNonScriptedEntities(false) DeregisterTimer(7) " }, { 38, 39, "DeregisterTimer(7) " }, { 999, 999, "" } };
    if (Go("scenario 18", Rules18, 5, 40,
        "Predicate(alive Me) F ? &0.IsValid() StartScriptingEntity(Me, &0, 4) ? ? GetHero() &0.FollowThing(Hero, 1, true) RegisterTimer() "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(7) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(7, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? GetHero() &0.StopFollowingThing(Hero) StartMovieSequence('', &1) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_ON_HIT', 2, false, true, "
        "false) &0.IsPerformingScriptTask() ? GetHero() &0.FollowThing(Hero, 1, true) PauseAllNonScriptedEntities(false) "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(7) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(7, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? GetHero() &0.StopFollowingThing(Hero) StartMovieSequence('', &1) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.FollowThing(Hero, 1, true) PauseAllNonScriptedEntities(false) "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(7) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(7, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? GetHero() &0.StopFollowingThing(Hero) StartMovieSequence('', &1) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_ON_HIT', 2, false, true, "
        "false) &0.IsPerformingScriptTask() ? GetHero() &0.FollowThing(Hero, 1, true) PauseAllNonScriptedEntities(false) "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(7) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(7, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? GetHero() &0.StopFollowingThing(Hero) StartMovieSequence('', &1) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_ON_HIT', 2, false, true, "
        "false) &0.IsPerformingScriptTask() ? GetHero() &0.FollowThing(Hero, 1, true) PauseAllNonScriptedEntities(false) "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(7) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(7, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? GetHero() &0.StopFollowingThing(Hero) StartMovieSequence('', &1) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_ON_HIT', 2, false, true, "
        "false) &0.IsPerformingScriptTask() ? GetHero() &0.FollowThing(Hero, 1, true) PauseAllNonScriptedEntities(false) "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(7) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(7, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? GetHero() &0.StopFollowingThing(Hero) StartMovieSequence('', &1) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_ON_HIT', 2, false, true, "
        "false) &0.IsPerformingScriptTask() ? GetHero() &0.FollowThing(Hero, 1, true) PauseAllNonScriptedEntities(false) "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(7) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(7, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? GetHero() &0.StopFollowingThing(Hero) StartMovieSequence('', &1) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_ON_HIT', 2, false, true, "
        "false) &0.IsPerformingScriptTask() ? GetHero() &0.FollowThing(Hero, 1, true) PauseAllNonScriptedEntities(false) "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(7) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? DeregisterTimer(7) ", Tails18)) return 1;
    static const Rule Rules19[] = { { "D+74cq", 0, 0, 3 }, { "P+68", 0, 0, 0 }, { "MsgIsHitBy", 1, 99, 1 }, { "RegisterTimer", 1, 1, 8 }, { "rand", 6, 8, 100 }, { "rand", 1, 100, 2 }, { "TextEntryExists", 4, 4, 1 }, { "P+68", 4, 0, 3 }, { "GetTimer", 5, 5, 6 }, { "GetTimer", 3, 102, 7 }, { "rand", 3, 3, 12345 } };
    static const Tail Tails19[] = { { 1, 3, "" }, { 4, 7, "DeregisterTimer(8) " }, { 8, 8, "PauseAllNonScriptedEntities(false) DeregisterTimer(8) " }, { 9, 12, "DeregisterTimer(8) " }, { 13, 13, "PauseAllNonScriptedEntities(false) DeregisterTimer(8) " }, { 14, 15, "DeregisterTimer(8) " }, { 16, 16, "PauseAllNonScriptedEntities(false) DeregisterTimer(8) " }, { 17, 18, "DeregisterTimer(8) " }, { 19, 19, "PauseAllNonScriptedEntities(false) DeregisterTimer(8) " }, { 20, 21, "DeregisterTimer(8) " }, { 22, 22, "PauseAllNonScriptedEntities(false) DeregisterTimer(8) " }, { 23, 24, "DeregisterTimer(8) " }, { 25, 25, "PauseAllNonScriptedEntities(false) DeregisterTimer(8) " }, { 26, 27, "DeregisterTimer(8) " }, { 28, 28, "PauseAllNonScriptedEntities(false) DeregisterTimer(8) " }, { 29, 30, "DeregisterTimer(8) " }, { 31, 31, "PauseAllNonScriptedEntities(false) DeregisterTimer(8) " }, { 32, 33, "DeregisterTimer(8) " }, { 34, 34, "PauseAllNonScriptedEntities(false) DeregisterTimer(8) " }, { 35, 36, "DeregisterTimer(8) " }, { 37, 37, "PauseAllNonScriptedEntities(false) DeregisterTimer(8) " }, { 38, 39, "DeregisterTimer(8) " }, { 999, 999, "" } };
    if (Go("scenario 19", Rules19, 11, 40,
        "Predicate(alive Me) F ? &0.IsValid() StartScriptingEntity(Me, &0, 4) ? ? GetHero() &0.FollowThing(Hero, 1, true) RegisterTimer() "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(8) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c08', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(8, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? GetHero() &0.StopFollowingThing(Hero) StartMovieSequence('', &1) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_ON_HIT', 2, false, true, "
        "false) &0.IsPerformingScriptTask() ? GetHero() &0.FollowThing(Hero, 1, true) PauseAllNonScriptedEntities(false) "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(8) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c08', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(8, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? GetHero() &0.StopFollowingThing(Hero) StartMovieSequence('', &1) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_ON_HIT', 2, false, true, "
        "false) &0.IsPerformingScriptTask() ? GetHero() &0.FollowThing(Hero, 1, true) PauseAllNonScriptedEntities(false) "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(8) Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? GetHero() &0.StopFollowingThing(Hero) "
        "StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_SISTER_ON_HIT', 2, false, true, false) &0.IsPerformingScriptTask() ? GetHero() &0.FollowThing(Hero, 1, true) "
        "PauseAllNonScriptedEntities(false) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(8) Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? GetHero() "
        "&0.StopFollowingThing(Hero) StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() "
        "&0.Speak(Hero, 'TEXT_QST_B10_SISTER_ON_HIT', 2, false, true, false) &0.IsPerformingScriptTask() ? GetHero() &0.FollowThing(Hero, 1, true) "
        "PauseAllNonScriptedEntities(false) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(8) Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? GetHero() "
        "&0.StopFollowingThing(Hero) StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() "
        "&0.Speak(Hero, 'TEXT_QST_B10_SISTER_ON_HIT', 2, false, true, false) &0.IsPerformingScriptTask() ? GetHero() &0.FollowThing(Hero, 1, true) "
        "PauseAllNonScriptedEntities(false) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(8) Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? GetHero() "
        "&0.StopFollowingThing(Hero) StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() "
        "&0.Speak(Hero, 'TEXT_QST_B10_SISTER_ON_HIT', 2, false, true, false) &0.IsPerformingScriptTask() ? GetHero() &0.FollowThing(Hero, 1, true) "
        "PauseAllNonScriptedEntities(false) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(8) Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? GetHero() "
        "&0.StopFollowingThing(Hero) StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() "
        "&0.Speak(Hero, 'TEXT_QST_B10_SISTER_ON_HIT', 2, false, true, false) &0.IsPerformingScriptTask() ? GetHero() &0.FollowThing(Hero, 1, true) "
        "PauseAllNonScriptedEntities(false) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(8) Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? GetHero() "
        "&0.StopFollowingThing(Hero) StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() "
        "&0.Speak(Hero, 'TEXT_QST_B10_SISTER_ON_HIT', 2, false, true, false) &0.IsPerformingScriptTask() ? GetHero() &0.FollowThing(Hero, 1, true) "
        "PauseAllNonScriptedEntities(false) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(8) Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? GetHero() "
        "&0.StopFollowingThing(Hero) StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() "
        "&0.Speak(Hero, 'TEXT_QST_B10_SISTER_ON_HIT', 2, false, true, false) &0.IsPerformingScriptTask() ? GetHero() &0.FollowThing(Hero, 1, true) "
        "PauseAllNonScriptedEntities(false) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(8) Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? GetHero() "
        "&0.StopFollowingThing(Hero) StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() "
        "&0.Speak(Hero, 'TEXT_QST_B10_SISTER_ON_HIT', 2, false, true, false) &0.IsPerformingScriptTask() ? GetHero() &0.FollowThing(Hero, 1, true) "
        "PauseAllNonScriptedEntities(false) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(8) Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? GetHero() "
        "&0.StopFollowingThing(Hero) StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() "
        "&0.Speak(Hero, 'TEXT_QST_B10_SISTER_ON_HIT', 2, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) "
        "DeregisterTimer(8) ", Tails19)) return 1;
    static const Rule Rules20[] = { { "D+74cq", 0, 0, 3 }, { "RegisterTimer", 2, 2, 6 }, { "MsgIsTalkedToBy", 1, 1, 1 }, { "P+68", 7, 0, 0 }, { "P+68", 3, 0, 0 }, { "AddNewConversation", 5, 6, 0 }, { "GetHealth", 1, 1, 0 } };
    static const Tail Tails20[] = { { 1, 3, "" }, { 4, 5, "DeregisterTimer(0) " }, { 6, 39, "DeregisterTimer(6) DeregisterTimer(0) " }, { 999, 999, "" } };
    if (Go("scenario 20", Rules20, 7, 40,
        "Predicate(alive Me) F ? &0.IsValid() StartScriptingEntity(Me, &0, 4) ? ? GetHero() &0.FollowThing(Hero, 1, true) RegisterTimer() "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? GetHero() &0.StopFollowingThing(Hero) ? FixMovieSequenceCamera(true) CameraUseCameraPoint('CAM_SC_GIRL', Me, "
        "-1, 0, -1) StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) FixMovieSequenceCamera(false) "
        "PauseAllNonScriptedEntities(false) GetThingWithScriptName('SickChildsMother') SetThingHasInformation(Me, false, false, false) RegisterTimer() "
        "&0.ClearCommands() SickChildsMother.GetPos() &0.MoveToPosition(4/5/6, 1, 1, false, true) IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? "
        "GetDistanceBetweenThings(Me, SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, "
        "Hero, 15) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 11) ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? GetDistanceBetweenThings(Me, "
        "SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 15) ? GetHero() "
        "IsDistanceBetweenThingsUnder(Me, Hero, 11) ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? GetDistanceBetweenThings(Me, "
        "SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 15) ? GetHero() "
        "IsDistanceBetweenThingsUnder(Me, Hero, 11) ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? GetDistanceBetweenThings(Me, "
        "SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 15) ? GetHero() "
        "IsDistanceBetweenThingsUnder(Me, Hero, 11) ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? GetDistanceBetweenThings(Me, "
        "SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 15) ? GetHero() "
        "IsDistanceBetweenThingsUnder(Me, Hero, 11) ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? GetDistanceBetweenThings(Me, "
        "SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 15) ? GetHero() "
        "IsDistanceBetweenThingsUnder(Me, Hero, 11) ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? GetDistanceBetweenThings(Me, "
        "SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 15) ? GetHero() "
        "IsDistanceBetweenThingsUnder(Me, Hero, 11) ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? GetDistanceBetweenThings(Me, "
        "SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 15) ? GetHero() "
        "IsDistanceBetweenThingsUnder(Me, Hero, 11) ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? GetDistanceBetweenThings(Me, "
        "SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 15) ? GetHero() "
        "IsDistanceBetweenThingsUnder(Me, Hero, 11) ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? GetDistanceBetweenThings(Me, "
        "SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 15) ? GetHero() "
        "IsDistanceBetweenThingsUnder(Me, Hero, 11) ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? GetDistanceBetweenThings(Me, "
        "SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 15) ? GetHero() "
        "IsDistanceBetweenThingsUnder(Me, Hero, 11) ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? GetDistanceBetweenThings(Me, "
        "SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 15) ? "
        "DeregisterTimer(6) DeregisterTimer(0) ", Tails20)) return 1;
    static const Rule Rules21[] = { { "D+74cq", 0, 0, 3 }, { "RegisterTimer", 1, 1, 3 }, { "MsgIsTalkedToBy", 2, 2, 1 }, { "MsgIsHitByAnySpecialAbilityFrom", 2, 101, 1 }, { "IsDistanceBetweenThingsUnder", 8, 8, 1 }, { "MsgIsHitBySpecialAbilityFrom", 5, 5, 1 }, { "GetDistanceBetweenThings", 8, 8, 9 }, { "MsgIsHitByAnySpecialAbilityFrom", 8, 9, 1 }, { "MsgIsHitBy", 6, 105, 1 }, { "TextEntryExists", 1, 2, 0 }, { "IsPerformingScriptTask", 1, 1, 1 } };
    static const Tail Tails21[] = { { 1, 3, "" }, { 4, 9, "DeregisterTimer(3) " }, { 10, 10, "PauseAllNonScriptedEntities(false) DeregisterTimer(3) " }, { 11, 14, "DeregisterTimer(0) DeregisterTimer(3) " }, { 15, 15, "PauseAllNonScriptedEntities(false) DeregisterTimer(0) DeregisterTimer(3) " }, { 16, 20, "DeregisterTimer(0) DeregisterTimer(3) " }, { 21, 21, "PauseAllNonScriptedEntities(false) DeregisterTimer(0) DeregisterTimer(3) " }, { 22, 26, "DeregisterTimer(0) DeregisterTimer(3) " }, { 27, 27, "PauseAllNonScriptedEntities(false) DeregisterTimer(0) DeregisterTimer(3) " }, { 28, 29, "DeregisterTimer(0) DeregisterTimer(3) " }, { 999, 999, "" } };
    if (Go("scenario 21", Rules21, 11, 30,
        "Predicate(alive Me) F ? &0.IsValid() StartScriptingEntity(Me, &0, 4) ? ? GetHero() &0.FollowThing(Hero, 1, true) RegisterTimer() "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(3) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() ? SetTimer(3, "
        "10) GetHero() &0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? GetHero() &0.StopFollowingThing(Hero) ? FixMovieSequenceCamera(true) CameraUseCameraPoint('CAM_SC_GIRL', Me, "
        "-1, 0, -1) StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_SISTER_TOLD_TO_FOLLOW_20', 0, false, true, false) &0.IsPerformingScriptTask() ? FixMovieSequenceCamera(false) "
        "PauseAllNonScriptedEntities(false) GetThingWithScriptName('SickChildsMother') SetThingHasInformation(Me, false, false, false) RegisterTimer() "
        "&0.ClearCommands() SickChildsMother.GetPos() &0.MoveToPosition(4/5/6, 1, 1, false, true) IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? "
        "GetDistanceBetweenThings(Me, SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, "
        "Hero, 15) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 11) ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') Me.MsgIsHitBySpecialAbilityFrom(14, 'SCRIPT_NAME_HERO') ? &0.ClearCommands() "
        "StartMovieSequence('', &2) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_SISTER_ON_HIT', 2, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) "
        "IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? GetDistanceBetweenThings(Me, SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, "
        "SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 15) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 11) ? ? &0.ClearCommands() "
        "SickChildsMother.GetPos() &0.MoveToPosition(4/5/6, 1, 1, false, true) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') Me.MsgIsHitBySpecialAbilityFrom(14, 'SCRIPT_NAME_HERO') ? &0.ClearCommands() "
        "StartMovieSequence('', &2) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_SISTER_ON_HIT', 2, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) "
        "IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? GetDistanceBetweenThings(Me, SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, "
        "SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 15) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 11) ? ? &0.ClearCommands() "
        "SickChildsMother.GetPos() &0.MoveToPosition(4/5/6, 1, 1, false, true) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') Me.MsgIsHitBySpecialAbilityFrom(14, 'SCRIPT_NAME_HERO') ? &0.ClearCommands() "
        "StartMovieSequence('', &2) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_SISTER_ON_HIT', 2, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) "
        "IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? GetDistanceBetweenThings(Me, SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, "
        "SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 15) ? &0.ClearCommands() &0.ClearAllActions() ? DeregisterTimer(0) "
        "DeregisterTimer(3) ", Tails21)) return 1;
    static const Rule Rules22[] = { { "D+74cq", 0, 0, 3 }, { "P+68", 0, 0, 0 }, { "MsgIsHitBy", 1, 99, 1 }, { "RegisterTimer", 1, 1, 8 }, { "MsgIsTalkedToBy", 1, 1, 1 }, { "rand", 8, 8, 7 }, { "TextEntryExists", 2, 2, 0 }, { "S+1c", 1, 0, 0 }, { "RegisterTimer", 2, 101, 2 }, { "IsPerformingScriptTask", 2, 3, 0 }, { "IsPerformingScriptTask", 6, 6, 0 }, { "GetHealth", 4, 6, 0 } };
    static const Tail Tails22[] = { { 1, 3, "" }, { 4, 5, "DeregisterTimer(8) " }, { 6, 6, "PauseAllNonScriptedEntities(false) DeregisterTimer(8) " }, { 7, 10, "DeregisterTimer(2) DeregisterTimer(8) " }, { 11, 11, "PauseAllNonScriptedEntities(false) DeregisterTimer(2) DeregisterTimer(8) " }, { 12, 16, "DeregisterTimer(2) DeregisterTimer(8) " }, { 17, 17, "PauseAllNonScriptedEntities(false) DeregisterTimer(2) DeregisterTimer(8) " }, { 18, 29, "DeregisterTimer(2) DeregisterTimer(8) " }, { 999, 999, "" } };
    if (Go("scenario 22", Rules22, 12, 30,
        "Predicate(alive Me) F ? &0.IsValid() StartScriptingEntity(Me, &0, 4) ? ? GetHero() &0.FollowThing(Hero, 1, true) RegisterTimer() "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? GetHero() &0.StopFollowingThing(Hero) ? FixMovieSequenceCamera(true) CameraUseCameraPoint('CAM_SC_GIRL', Me, "
        "-1, 0, -1) StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_SISTER_TOLD_TO_FOLLOW_20', 0, false, true, false) &0.IsPerformingScriptTask() ? FixMovieSequenceCamera(false) "
        "PauseAllNonScriptedEntities(false) GetThingWithScriptName('SickChildsMother') SetThingHasInformation(Me, false, false, false) RegisterTimer() "
        "&0.ClearCommands() SickChildsMother.GetPos() &0.MoveToPosition(4/5/6, 1, 1, false, true) IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? "
        "GetDistanceBetweenThings(Me, SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, "
        "Hero, 15) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 11) ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? "
        "&0.ClearCommands() StartMovieSequence('', &2) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_SISTER_ON_HIT', 2, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) "
        "IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? GetDistanceBetweenThings(Me, SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, "
        "SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 15) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 11) ? ? &0.ClearCommands() "
        "SickChildsMother.GetPos() &0.MoveToPosition(4/5/6, 1, 1, false, true) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? "
        "&0.ClearCommands() StartMovieSequence('', &2) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_SISTER_ON_HIT', 2, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) "
        "IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? GetDistanceBetweenThings(Me, SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, "
        "SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 15) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 11) ? ? &0.ClearCommands() "
        "SickChildsMother.GetPos() &0.MoveToPosition(4/5/6, 1, 1, false, true) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? "
        "&0.ClearCommands() StartMovieSequence('', &2) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) "
        "PauseAllNonScriptedEntities(false) IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? GetDistanceBetweenThings(Me, SickChildsMother) GetHero() "
        "GetDistanceBetweenThings(Hero, SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 15) ? GetHero() IsDistanceBetweenThingsUnder(Me, "
        "Hero, 11) ? ? &0.ClearCommands() SickChildsMother.GetPos() &0.MoveToPosition(4/5/6, 1, 1, false, true) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? &0.ClearCommands() StartMovieSequence('', &2) PauseAllNonScriptedEntities(true) &0.GetScriptThing() "
        "GetHealth(Scripted) PauseAllNonScriptedEntities(false) IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? GetDistanceBetweenThings(Me, "
        "SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 15) ? GetHero() "
        "IsDistanceBetweenThingsUnder(Me, Hero, 11) ? DeregisterTimer(2) DeregisterTimer(8) ", Tails22)) return 1;
    static const Rule Rules23[] = { { "D+74cq", 0, 0, 3 }, { "IsPerformingScriptTask", 1, 100, 0 }, { "RegisterTimer", 2, 2, 5 }, { "MsgIsTalkedToBy", 2, 2, 1 }, { "GetTimer", 8, 8, 0 }, { "MsgIsTalkedToBy", 1, 100, 1 }, { "MsgIsHitBy", 4, 4, 1 }, { "StartScriptingEntity", 5, 7, 1 }, { "P+6a", 9, 0, 3 }, { "S+1c", 2, 0, 0 }, { "RegisterTimer", 1, 100, 3 }, { "GetDistanceBetweenThings", 1, 1, 6 }, { "GetHealth", 1, 1, 1000 }, { "S+1c", 5, 0, 3 }, { "AddNewConversation", 8, 8, 0 } };
    static const Tail Tails23[] = { { 1, 3, "" }, { 4, 5, "DeregisterTimer(3) " }, { 6, 6, "PauseAllNonScriptedEntities(false) DeregisterTimer(3) " }, { 7, 10, "DeregisterTimer(5) DeregisterTimer(3) " }, { 11, 11, "PauseAllNonScriptedEntities(false) DeregisterTimer(5) DeregisterTimer(3) " }, { 12, 16, "DeregisterTimer(5) DeregisterTimer(3) " }, { 17, 17, "PauseAllNonScriptedEntities(false) DeregisterTimer(5) DeregisterTimer(3) " }, { 18, 22, "DeregisterTimer(5) DeregisterTimer(3) " }, { 23, 23, "PauseAllNonScriptedEntities(false) DeregisterTimer(5) DeregisterTimer(3) " }, { 24, 28, "DeregisterTimer(5) DeregisterTimer(3) " }, { 29, 29, "PauseAllNonScriptedEntities(false) DeregisterTimer(5) DeregisterTimer(3) " }, { 30, 30, "DeregisterTimer(5) DeregisterTimer(3) " }, { 31, 31, "PauseAllNonScriptedEntities(false) DeregisterTimer(5) DeregisterTimer(3) " }, { 32, 36, "DeregisterTimer(5) DeregisterTimer(3) " }, { 37, 37, "PauseAllNonScriptedEntities(false) DeregisterTimer(5) DeregisterTimer(3) " }, { 38, 42, "DeregisterTimer(5) DeregisterTimer(3) " }, { 43, 43, "PauseAllNonScriptedEntities(false) DeregisterTimer(5) DeregisterTimer(3) " }, { 44, 48, "DeregisterTimer(5) DeregisterTimer(3) " }, { 49, 49, "PauseAllNonScriptedEntities(false) DeregisterTimer(5) DeregisterTimer(3) " }, { 50, 54, "DeregisterTimer(5) DeregisterTimer(3) " }, { 999, 999, "" } };
    if (Go("scenario 23", Rules23, 15, 55,
        "Predicate(alive Me) F ? &0.IsValid() StartScriptingEntity(Me, &0, 4) ? ? GetHero() &0.FollowThing(Hero, 1, true) RegisterTimer() "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? GetHero() &0.StopFollowingThing(Hero) ? FixMovieSequenceCamera(true) CameraUseCameraPoint('CAM_SC_GIRL', Me, "
        "-1, 0, -1) StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_SISTER_TOLD_TO_FOLLOW_20', 0, false, true, false) &0.IsPerformingScriptTask() ? FixMovieSequenceCamera(false) "
        "PauseAllNonScriptedEntities(false) GetThingWithScriptName('SickChildsMother') SetThingHasInformation(Me, false, false, false) RegisterTimer() "
        "&0.ClearCommands() SickChildsMother.GetPos() &0.MoveToPosition(4/5/6, 1, 1, false, true) IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? "
        "GetDistanceBetweenThings(Me, SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, "
        "Hero, 15) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 11) ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.ClearCommands() StartMovieSequence('', "
        "&1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_THIS_WAY', 0, false, "
        "true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? GetDistanceBetweenThings(Me, "
        "SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 15) ? GetHero() "
        "IsDistanceBetweenThingsUnder(Me, Hero, 11) ? ? &0.ClearCommands() SickChildsMother.GetPos() &0.MoveToPosition(4/5/6, 1, 1, false, true) "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.ClearCommands() StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() "
        "GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_THIS_WAY', 0, false, true, false) &0.IsPerformingScriptTask() ? "
        "PauseAllNonScriptedEntities(false) Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') "
        "IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? GetDistanceBetweenThings(Me, SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, "
        "SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 15) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 11) ? ? &0.ClearCommands() "
        "SickChildsMother.GetPos() &0.MoveToPosition(4/5/6, 1, 1, false, true) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.ClearCommands() "
        "StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_SISTER_THIS_WAY', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? "
        "GetDistanceBetweenThings(Me, SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, "
        "Hero, 15) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 11) ? ? &0.ClearCommands() SickChildsMother.GetPos() &0.MoveToPosition(4/5/6, 1, 1, "
        "false, true) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.ClearCommands() StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) "
        "&0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_THIS_WAY', 0, false, true, false) &0.IsPerformingScriptTask() ? "
        "PauseAllNonScriptedEntities(false) Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? &0.ClearCommands() StartMovieSequence('', &2) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_ON_HIT', 2, false, true, "
        "false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? "
        "GetDistanceBetweenThings(Me, SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, "
        "Hero, 15) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 11) ? ? &0.ClearCommands() SickChildsMother.GetPos() &0.MoveToPosition(4/5/6, 1, 1, "
        "false, true) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.ClearCommands() StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) "
        "&0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_THIS_WAY', 0, false, true, false) &0.IsPerformingScriptTask() ? "
        "PauseAllNonScriptedEntities(false) Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') "
        "IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? GetDistanceBetweenThings(Me, SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, "
        "SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 15) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 11) ? ? &0.ClearCommands() "
        "SickChildsMother.GetPos() &0.MoveToPosition(4/5/6, 1, 1, false, true) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.ClearCommands() "
        "StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_SISTER_THIS_WAY', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) "
        "Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? "
        "GetDistanceBetweenThings(Me, SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, "
        "Hero, 15) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 11) ? ? &0.ClearCommands() SickChildsMother.GetPos() &0.MoveToPosition(4/5/6, 1, 1, "
        "false, true) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.ClearCommands() StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) "
        "&0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_THIS_WAY', 0, false, true, false) &0.IsPerformingScriptTask() ? "
        "PauseAllNonScriptedEntities(false) Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') "
        "IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) F ? GetDistanceBetweenThings(Me, SickChildsMother) GetHero() GetDistanceBetweenThings(Hero, "
        "SickChildsMother) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 15) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 11) ? ? &0.ClearCommands() "
        "SickChildsMother.GetPos() &0.MoveToPosition(4/5/6, 1, 1, false, true) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.ClearCommands() "
        "StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_SISTER_THIS_WAY', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) DeregisterTimer(5) "
        "DeregisterTimer(3) ", Tails23)) return 1;
    static const Rule Rules24[] = { { "D+74cq", 0, 0, 3 }, { "IsDistanceBetweenThingsUnder", 1, 1, 1 }, { "MsgIsTalkedToBy", 6, 8, 1 }, { "TextEntryExists", 1, 1, 0 } };
    static const Tail Tails24[] = { { 1, 3, "" }, { 4, 20, "DeregisterTimer(0) " }, { 21, 21, "PauseAllNonScriptedEntities(false) DeregisterTimer(0) " }, { 22, 22, "DeregisterTimer(0) DeregisterTimer(0) " }, { 23, 25, "S+1c=1 " }, { 26, 26, "PauseAllNonScriptedEntities(false) S+1c=1 " }, { 27, 29, "S+1c=1 " }, { 999, 999, "" } };
    if (Go("scenario 24", Rules24, 4, 30,
        "Predicate(alive Me) F ? &0.IsValid() StartScriptingEntity(Me, &0, 4) ? ? GetHero() &0.FollowThing(Hero, 1, true) RegisterTimer() "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(0, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(0, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(0, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(0, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(0) ? GetHero() &0.StopFollowingThing(Hero) AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, 'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() "
        "&0.PlayAnimation('D+c00', false, false, false, true, false, false, false) &0.IsPerformingScriptTask() ? SetTimer(0, 10) GetHero() "
        "&0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? GetHero() &0.StopFollowingThing(Hero) ? FixMovieSequenceCamera(true) CameraUseCameraPoint('CAM_SC_GIRL', Me, "
        "-1, 0, -1) StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_SISTER_TOLD_TO_FOLLOW_20', 0, false, true, false) &0.IsPerformingScriptTask() ? FixMovieSequenceCamera(false) "
        "PauseAllNonScriptedEntities(false) GetThingWithScriptName('SickChildsMother') SetThingHasInformation(Me, false, false, false) RegisterTimer() "
        "&0.ClearCommands() SickChildsMother.GetPos() &0.MoveToPosition(4/5/6, 1, 1, false, true) IsDistanceBetweenThingsUnder(Me, SickChildsMother, 2) ? "
        "DeregisterTimer(0) DeregisterTimer(0) ClearThingHasInformation(Me) ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? ? StartMovieSequence('', &2) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_REMINDER', 0, false, true, "
        "false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "Me.MsgIsHitByAnySpecialAbilityFrom('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? ? StartMovieSequence('', &2) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_REMINDER', 0, false, true, "
        "false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) S+1c=1 ", Tails24)) return 1;
    static const Rule Rules25[] = { { "D+74cq", 0, 0, 3 }, { "P+68", 0, 0, 0 }, { "MsgIsHitBy", 1, 99, 1 }, { "RegisterTimer", 1, 1, -1 }, { "P+6a", 5, 0, 2 }, { "IsActiveThreadTerminating", 1, 1, 0 }, { "IsPerformingScriptTask", 1, 1, 1 }, { "IsPerformingScriptTask", 6, 6, 1 }, { "P+68", 3, 0, 4 }, { "GetTimer", 1, 1, 2 } };
    static const Tail Tails25[] = { { 1, 3, "" }, { 4, 5, "DeregisterTimer(-1) " }, { 6, 7, "PauseAllNonScriptedEntities(false) DeregisterTimer(-1) " }, { 8, 11, "DeregisterTimer(-1) " }, { 12, 12, "PauseAllNonScriptedEntities(false) DeregisterTimer(-1) " }, { 13, 16, "DeregisterTimer(-1) " }, { 17, 18, "PauseAllNonScriptedEntities(false) DeregisterTimer(-1) " }, { 19, 19, "DeregisterTimer(-1) " }, { 20, 21, "" }, { 22, 22, "PauseAllNonScriptedEntities(false) " }, { 23, 24, "" }, { 25, 25, "PauseAllNonScriptedEntities(false) " }, { 26, 27, "" }, { 28, 28, "PauseAllNonScriptedEntities(false) " }, { 29, 30, "" }, { 31, 31, "PauseAllNonScriptedEntities(false) " }, { 32, 33, "" }, { 34, 34, "PauseAllNonScriptedEntities(false) " }, { 35, 36, "" }, { 37, 37, "PauseAllNonScriptedEntities(false) " }, { 38, 39, "" }, { 999, 999, "" } };
    if (Go("scenario 25", Rules25, 10, 40,
        "Predicate(alive Me) F ? &0.IsValid() StartScriptingEntity(Me, &0, 4) ? ? GetHero() &0.FollowThing(Hero, 1, true) RegisterTimer() "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(-1) Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? GetHero() &0.StopFollowingThing(Hero) "
        "StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_SISTER_ON_HIT', 2, false, true, false) &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() ? GetHero() &0.FollowThing(Hero, 1, "
        "true) PauseAllNonScriptedEntities(false) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(-1) ? GetHero() &0.StopFollowingThing(Hero) "
        "AddNewConversation(Me, false, false) GetHero() AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, "
        "'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() &0.PlayAnimation('D+c00', false, false, false, true, false, false, false) "
        "&0.IsPerformingScriptTask() ? SetTimer(-1, 10) GetHero() &0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? GetHero() "
        "&0.StopFollowingThing(Hero) StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() "
        "&0.Speak(Hero, 'TEXT_QST_B10_SISTER_ON_HIT', 2, false, true, false) &0.IsPerformingScriptTask() ? GetHero() &0.FollowThing(Hero, 1, true) "
        "PauseAllNonScriptedEntities(false) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? GetTimer(-1) ? GetHero() &0.StopFollowingThing(Hero) "
        "AddNewConversation(Me, false, false) GetHero() AddPersonToConversation(0, Hero) GetHero() AddLineToConversation(0, "
        "'TEXT_QST_B10_SISTER_CALLS_OVER_10', false, Me, Hero) rand() &0.PlayAnimation('D+c00', false, false, false, true, false, false, false) "
        "&0.IsPerformingScriptTask() ? SetTimer(-1, 10) GetHero() &0.FollowThing(Hero, 1, true) Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? GetHero() "
        "&0.StopFollowingThing(Hero) StartMovieSequence('', &1) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() "
        "&0.Speak(Hero, 'TEXT_QST_B10_SISTER_ON_HIT', 2, false, true, false) &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() ? GetHero() "
        "&0.FollowThing(Hero, 1, true) PauseAllNonScriptedEntities(false) Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? GetHero() &0.StopFollowingThing(Hero) "
        "DeregisterTimer(-1) ClearThingHasInformation(Me) ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? StartMovieSequence('', "
        "&2) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_ON_HIT', 0, false, true, "
        "false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "? StartMovieSequence('', &2) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_SISTER_ON_HIT', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? StartMovieSequence('', &2) PauseAllNonScriptedEntities(true) "
        "&0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_ON_HIT', 0, false, true, false) &0.IsPerformingScriptTask() ? "
        "PauseAllNonScriptedEntities(false) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? StartMovieSequence('', &2) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_ON_HIT', 0, false, true, "
        "false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') "
        "? StartMovieSequence('', &2) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_B10_SISTER_ON_HIT', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? StartMovieSequence('', &2) PauseAllNonScriptedEntities(true) "
        "&0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_ON_HIT', 0, false, true, false) &0.IsPerformingScriptTask() ? "
        "PauseAllNonScriptedEntities(false) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') Me.MsgIsHitBy('SCRIPT_NAME_HERO') ? StartMovieSequence('', &2) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_B10_SISTER_ON_HIT', 0, false, true, "
        "false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) ", Tails25)) return 1;
    printf("00ec68a0_TEST PASS\n");
    return 0;
}
